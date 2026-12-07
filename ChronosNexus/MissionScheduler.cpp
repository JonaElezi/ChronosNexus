#include "MissionScheduler.h"
#include <algorithm>
#include <limits>

using namespace std;

ScheduleResult MissionScheduler::scheduleMissions(
    const Galaxy& galaxy,
    vector<Spacecraft> spacecrafts,
    vector<Mission> missions,
    const RouteWeights& weights,
    MetaOptimizer* optimizer)
{
    ScheduleResult result;

    // Sort missions by priority and deadline
    sort(missions.begin(), missions.end(),
        [](const Mission& a, const Mission& b)
        {
            if (a.priority != b.priority)
                return a.priority > b.priority;

            return a.deadline < b.deadline;
        });

    // Process each mission within the computational budget
    for (size_t missionIndex = 0;
        missionIndex < missions.size();
        missionIndex++)
    {
        const Mission& mission = missions[missionIndex];

        // Preserve completed assignments when budget is exhausted
        if (optimizer && !optimizer->isBudgetAvailable())
        {
            optimizer->markBudgetExceeded();
            result.budgetExceeded = true;

            // Register all remaining missions as unscheduled
            for (size_t j = missionIndex; j < missions.size(); j++)
            {
                result.unscheduledMissions.push_back(missions[j].id);
                result.unscheduledCount++;
            }

            return result;
        }

        int bestShip = -1;

        double bestCost =
            numeric_limits<double>::infinity();

        MissionAssignment bestAssignment;
        // Calculate the route using the shared computational budget
        PathResult route = RoutePlanner::findOptimalRoute(
            galaxy,
            mission.origin,
            mission.destination,
            weights,
            optimizer
        );

        // Handle interruption during route planning
        if (route.budgetExceeded)
        {
            result.budgetExceeded = true;

            // Preserve previous assignments and register remaining missions
            for (size_t j = missionIndex; j < missions.size(); j++)
            {
                result.unscheduledMissions.push_back(missions[j].id);
                result.unscheduledCount++;
            }

            return result;
        }

        if (!route.found)
        {
            result.unscheduledMissions.push_back(mission.id);
            result.unscheduledCount++;
            continue;
        }

        // Verify that every route segment supports the cargo
        bool sufficientRouteCapacity = true;

        const auto& adjacencyList =
            galaxy.getAdjacencyList();

        for (size_t j = 0; j < route.routeIds.size(); j++)
        {
            int from = route.path[j];
            int routeId = route.routeIds[j];

            bool validSegment = false;

            for (const Route& edge : adjacencyList[from])
            {
                if (edge.id == routeId)
                {
                    validSegment =
                        edge.available &&
                        edge.capacity >= mission.cargoAmount;

                    break;
                }
            }

            if (!validSegment)
            {
                sufficientRouteCapacity = false;
                break;
            }
        }

        if (!sufficientRouteCapacity)
        {
            result.unscheduledMissions.push_back(mission.id);
            result.unscheduledCount++;
            continue;
        }

        // Find the best available spacecraft
        for (int i = 0; i < spacecrafts.size(); i++)
        {
            ++result.spacecraftCandidatesEvaluated;
            const Spacecraft& ship = spacecrafts[i];

            // Check the time budget during spacecraft selection
            if (optimizer && !optimizer->isTimeAvailable())
            {
                optimizer->markBudgetExceeded();
                result.budgetExceeded = true;

                // Register all remaining missions as unscheduled
                for (size_t j = missionIndex; j < missions.size(); j++)
                {
                    result.unscheduledMissions.push_back(missions[j].id);
                    result.unscheduledCount++;
                }

                return result;
            }

            if (!ship.available)
                continue;

            if (ship.currentLocation != mission.origin)
                continue;

            if (ship.cargoCapacity < mission.cargoAmount)
                continue;

            if (ship.speed <= 0 ||
                ship.speed < mission.minimumSpeed)
                continue;

            if (ship.currentFuel < route.totalFuel)
                continue;

            double reliability =
                ship.reliability * route.totalReliability;

            if (reliability < mission.minimumReliability)
                continue;

            double departure = ship.availableTime;

            double arrival =
                departure + route.totalTime / ship.speed;

            if (arrival > mission.deadline)
                continue;

            double cost =
                route.totalCost +
                ship.operatingCost *
                (arrival - departure);

            if (cost < bestCost)
            {
                bestCost = cost;
                bestShip = i;

                bestAssignment.missionId = mission.id;
                bestAssignment.spacecraftId = ship.id;
                bestAssignment.departureTime = departure;
                bestAssignment.arrivalTime = arrival;
                bestAssignment.fuelUsed = route.totalFuel;
                bestAssignment.totalCost = cost;
                bestAssignment.route = route;
            }
        }

        // Assign mission to the selected spacecraft
        if (bestShip != -1)
        {
            result.assignments.push_back(bestAssignment);

            result.scheduledCount++;

            result.totalCost += bestAssignment.totalCost;
            result.totalFuelUsed += bestAssignment.fuelUsed;

            spacecrafts[bestShip].currentFuel -=
                bestAssignment.fuelUsed;

            spacecrafts[bestShip].availableTime =
                bestAssignment.arrivalTime;

            spacecrafts[bestShip].currentLocation =
                mission.destination;
        }
        else
        {
            result.unscheduledMissions.push_back(mission.id);

            result.unscheduledCount++;
        }
    }

    return result;
}