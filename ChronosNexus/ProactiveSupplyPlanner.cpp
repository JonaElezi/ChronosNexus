#include "ProactiveSupplyPlanner.h"

#include <algorithm>
#include <chrono>
#include <iostream>
#include <cmath>
#include <limits>
#include <map>
#include <stdexcept>

using namespace std;

// Generate proactive supply missions
ProactiveSupplyResult ProactiveSupplyPlanner::planSupplies(
    const Galaxy& galaxy,
    const PredictionResult& predictions,
    const vector<Spacecraft>& spacecrafts,
    const RouteWeights& weights,
    double forecastDays,
    int firstMissionId,
    MetaOptimizer* optimizer)
{
    if (!isfinite(forecastDays) || forecastDays < 0)
        throw invalid_argument("Invalid forecast horizon.");

    auto start = chrono::steady_clock::now();

    ProactiveSupplyResult result;

    const auto& planets = galaxy.getPlanets();

    // Track available surplus without allocating it twice
    map<pair<int, ResourceType>, double> surplus;

    for (const Planet& planet : planets)
    {
        for (const Resource& resource : planet.resources)
        {
            double futureQuantity =
                resource.quantity +
                (resource.productionRate -
                    resource.consumptionRate) * forecastDays;

            // Protect both current and future reserves
            double available = max(
                0.0,
                min(resource.quantity, futureQuantity) -
                resource.minimumRequired
            );

            surplus[{planet.id, resource.type}] += available;
        }
    }

    // Process shortages in urgency order
    auto orderedPredictions = predictions.predictions;

    stable_sort(
        orderedPredictions.begin(),
        orderedPredictions.end(),
        [](const ShortagePrediction& a,
            const ShortagePrediction& b)
        {
            if (a.level != b.level)
                return a.level > b.level;

            if (a.daysUntilMinimum != b.daysUntilMinimum)
                return a.daysUntilMinimum < b.daysUntilMinimum;

            return a.importance > b.importance;
        }
    );

    int nextMissionId = firstMissionId;

    // Track the shortage associated with each mission
    map<int, size_t> missionToShortage;

    vector<double> required;
    vector<double> scheduled;

    // Register all shortages before starting optimization
    for (const ShortagePrediction& prediction :
        orderedPredictions)
    {
        if (!prediction.shortageExpected ||
            prediction.recommendedSupply <= 0)
            continue;

        required.push_back(prediction.recommendedSupply);
        scheduled.push_back(0.0);

        result.shortagesAnalyzed++;

        result.totalRequiredSupply +=
            prediction.recommendedSupply;
    }

    size_t nextShortageIndex = 0;

    // Process shortages within the computational budget
    for (const ShortagePrediction& prediction :
        orderedPredictions)
    {
        if (!prediction.shortageExpected ||
            prediction.recommendedSupply <= 0)
            continue;

        if (optimizer && !optimizer->isBudgetAvailable())
        {
            optimizer->markBudgetExceeded();
            result.budgetExceeded = true;
            break;
        }

        size_t shortageIndex = nextShortageIndex++;

        double remaining = prediction.recommendedSupply;

        // Use depletion as the emergency deadline
        // when the minimum reserve is already violated
        double deadline = prediction.daysUntilMinimum;

        if (deadline <= 0)
            deadline = prediction.daysUntilDepletion;

        deadline = min(deadline, forecastDays);

        if (deadline <= 0)
            continue;

        struct Candidate
        {
            int planetId;
            double capacity;
            PathResult route;
        };

        vector<Candidate> candidates;

        // Find feasible supply sources
        for (const Planet& planet : planets)
        {
            if (planet.id == prediction.planetId)
                continue;

            auto key = make_pair(
                planet.id,
                prediction.resourceType
            );

            auto stock = surplus.find(key);

            if (stock == surplus.end() ||
                stock->second <= 0)
                continue;

            double shipCapacity = 0;

            // Search for supply routes using the shared budget
            PathResult route =
                RoutePlanner::findOptimalRoute(
                    galaxy,
                    planet.id,
                    prediction.planetId,
                    weights,
                    optimizer
                );

            // Stop candidate exploration if the budget is exhausted
            if (route.budgetExceeded)
            {
                result.budgetExceeded = true;
                break;
            }

            if (!route.found)
                continue;

            // Identify spacecraft capable of this delivery
            for (const Spacecraft& ship : spacecrafts)
            {
                // Check the time budget during spacecraft selection
                if (optimizer && !optimizer->isTimeAvailable())
                {
                    optimizer->markBudgetExceeded();
                    result.budgetExceeded = true;
                    break;
                }

                if (!ship.available ||
                    ship.currentLocation != planet.id ||
                    ship.speed <= 0 ||
                    ship.currentFuel < route.totalFuel)
                    continue;

                double arrival =
                    ship.availableTime +
                    route.totalTime / ship.speed;

                if (arrival > deadline)
                    continue;

                shipCapacity = max(
                    shipCapacity,
                    ship.cargoCapacity
                );
            }

            // Stop candidate processing after budget interruption
            if (result.budgetExceeded)
            {
                break;
            }

            if (shipCapacity <= 0)
                continue;

            // Calculate the route bottleneck capacity
            double routeCapacity =
                numeric_limits<double>::infinity();

            const auto& adjacency =
                galaxy.getAdjacencyList();

            for (size_t j = 0;
                j < route.routeIds.size(); j++)
            {
                double segmentCapacity = 0;

                for (const Route& edge :
                    adjacency[route.path[j]])
                {
                    if (edge.id == route.routeIds[j] &&
                        edge.available)
                    {
                        segmentCapacity = edge.capacity;
                        break;
                    }
                }

                routeCapacity = min(
                    routeCapacity,
                    segmentCapacity
                );
            }

            double capacity = min(
                shipCapacity,
                routeCapacity
            );

            if (capacity <= 0)
                continue;

            candidates.push_back(
                { planet.id, capacity, route }
            );
        }

        // Stop generating missions after budget interruption
        if (result.budgetExceeded)
        {
            break;
        }

        // Prefer lower-cost supply routes
        sort(
            candidates.begin(),
            candidates.end(),
            [](const Candidate& a, const Candidate& b)
            {
                if (a.route.totalCost != b.route.totalCost)
                    return a.route.totalCost <
                    b.route.totalCost;

                return a.planetId < b.planetId;
            }
        );

        // Allocate resources and split large deliveries
        for (const Candidate& candidate : candidates)
        {
            auto key = make_pair(
                candidate.planetId,
                prediction.resourceType
            );

            double& available = surplus[key];

            while (remaining > 1e-9 &&
                available > 1e-9)
            {
                // Check time budget during mission generation
                if (optimizer && !optimizer->isTimeAvailable())
                {
                    optimizer->markBudgetExceeded();
                    result.budgetExceeded = true;
                    break;
                }

                double amount = min(
                    remaining,
                    min(available, candidate.capacity)
                );

                if (amount <= 1e-9)
                    break;

                Mission mission;

                mission.id = nextMissionId++;
                mission.name = "Proactive Supply";

                mission.origin = candidate.planetId;
                mission.destination = prediction.planetId;

                mission.cargoType =
                    prediction.resourceType;

                mission.cargoAmount = amount;
                mission.deadline = deadline;

                mission.priority =
                    100 + static_cast<int>(prediction.level);

                mission.importance =
                    prediction.importance;

                result.missions.push_back(mission);

                missionToShortage[mission.id] =
                    shortageIndex;

                ProactiveDelivery delivery;

                delivery.missionId = mission.id;
                delivery.sourcePlanet = mission.origin;
                delivery.destinationPlanet =
                    mission.destination;

                delivery.resourceType = mission.cargoType;
                delivery.amount = amount;
                delivery.deadline = deadline;

                delivery.transportCost =
                    candidate.route.totalCost;

                delivery.urgency = prediction.level;
                delivery.route = candidate.route;

                result.deliveries.push_back(delivery);

                available -= amount;
                remaining -= amount;

                result.totalPlannedSupply += amount;
            }

            // Stop allocation when the budget is exhausted
            if (result.budgetExceeded || remaining <= 1e-9)
                break;
        }

        // Stop processing further shortages
        if (result.budgetExceeded)
        {
            break;
        }
}

    // Schedule generated missions using the shared budget
    result.schedule = MissionScheduler::scheduleMissions(
        galaxy,
        spacecrafts,
        result.missions,
        weights,
        optimizer
    );

    // Propagate budget interruption from mission scheduling
    if (result.schedule.budgetExceeded)
    {
        result.budgetExceeded = true;
    }

    // Map mission IDs to cargo amounts
    map<int, double> missionAmounts;

    for (const Mission& mission : result.missions)
    {
        missionAmounts[mission.id] =
            mission.cargoAmount;
    }

    // Count only successfully scheduled deliveries
    for (const MissionAssignment& assignment :
        result.schedule.assignments)
    {
        double amount =
            missionAmounts.at(assignment.missionId);

        size_t index =
            missionToShortage.at(assignment.missionId);

        scheduled[index] += amount;

        result.totalScheduledSupply += amount;
    }

    // Evaluate shortage coverage
    for (size_t i = 0; i < required.size(); i++)
    {
        if (scheduled[i] + 1e-9 >= required[i])
        {
            result.shortagesCovered++;
        }
        else if (scheduled[i] > 1e-9)
        {
            result.partiallyCoveredShortages++;
        }
        else
        {
            result.uncoveredShortages++;
        }
    }

    result.remainingShortage = max(
        0.0,
        result.totalRequiredSupply -
        result.totalScheduledSupply
    );

    auto end = chrono::steady_clock::now();

    result.executionTime =
        chrono::duration<double, milli>(
            end - start
        ).count();

    return result;
}

// Display proactive supply planning statistics
void ProactiveSupplyPlanner::displayResults(
    const ProactiveSupplyResult& result)
{
    cout << "\n===== PROACTIVE SUPPLY PLANNING =====\n";

    cout << "Shortages analyzed: "
        << result.shortagesAnalyzed << endl;

    cout << "Fully covered shortages: "
        << result.shortagesCovered << endl;

    cout << "Partially covered shortages: "
        << result.partiallyCoveredShortages << endl;

    cout << "Uncovered shortages: "
        << result.uncoveredShortages << endl;

    cout << "\nTotal required supply: "
        << result.totalRequiredSupply << endl;

    cout << "Total planned supply: "
        << result.totalPlannedSupply << endl;

    cout << "Total scheduled supply: "
        << result.totalScheduledSupply << endl;

    cout << "Remaining shortage: "
        << result.remainingShortage << endl;

    cout << "\nGenerated missions: "
        << result.missions.size() << endl;

    cout << "Scheduled missions: "
        << result.schedule.scheduledCount << endl;

    cout << "Unscheduled missions: "
        << result.schedule.unscheduledCount << endl;

    cout << "Total transport cost: "
        << result.schedule.totalCost << endl;

    cout << "Total fuel used: "
        << result.schedule.totalFuelUsed << endl;

    for (const MissionAssignment& assignment :
        result.schedule.assignments)
    {
        cout << "\nMission ID: "
            << assignment.missionId << endl;

        cout << "Spacecraft ID: "
            << assignment.spacecraftId << endl;

        cout << "Departure time: "
            << assignment.departureTime << endl;

        cout << "Arrival time: "
            << assignment.arrivalTime << endl;
    }

    cout << "\nPlanning execution time: "
        << result.executionTime << " ms" << endl;
}