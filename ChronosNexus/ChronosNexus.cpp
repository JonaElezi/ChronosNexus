#include <iostream>
#include "Galaxy.h"
#include "RoutePlanner.h"
#include "ResourceAllocator.h"
#include "MissionScheduler.h"
#include "ColonyOptimizer.h"
#include "EventManager.h"
#include "IncrementalReplanner.h"
#include "PerformanceBenchmark.h"
#include "DatasetGenerator.h"
#include "AdvancedRoutePlanner.h"
#include <chrono>
#include <cmath>
#include "RoutePlannerTests.h"
#include "ResourcePredictor.h"
#include "ProactiveSupplyPlanner.h"
#include "UncertaintyAnalyzer.h"
#include "CivilizationScore.h"
#include "MetaOptimizer.h"
#include "MissionReplanner.h"
#include <unordered_set>

using namespace std;

int main()
{
    const auto programStart = std::chrono::steady_clock::now();
    double benchmarkReduction = 0.0;
    bool benchmarkReductionAvailable = false;
    int benchmarkQueries = 0;
    cout << "==================================" << endl;
    cout << "         CHRONOS NEXUS" << endl;
    cout << "  Interstellar Civilization System" << endl;
    cout << "==================================" << endl;

    Galaxy galaxy;

    // Create planets
    Planet earth;
    earth.id = 0;
    earth.name = "Earth";
    earth.population = 8000000000LL;

    Planet mars;
    mars.id = 1;
    mars.name = "Mars";
    mars.population = 500000;

    Planet jupiter;
    jupiter.id = 2;
    jupiter.name = "Jupiter";
    jupiter.population = 200000;


    // Earth food resources
    Resource earthFood;
    earthFood.type = ResourceType::Food;
    earthFood.quantity = 1000;
    earthFood.minimumRequired = 400;
    earthFood.storageCapacity = 2000;
    earthFood.importance = 5;
    earthFood.productionRate = 100;
    earthFood.consumptionRate = 60;

    earth.resources.push_back(earthFood);

    // Mars food resources
    Resource marsFood;
    marsFood.type = ResourceType::Food;
    marsFood.quantity = 100;
    marsFood.minimumRequired = 500;
    marsFood.storageCapacity = 1000;
    marsFood.importance = 10;
    marsFood.productionRate = 20;
    marsFood.consumptionRate = 80;

    mars.resources.push_back(marsFood);

    // Jupiter food resources
    Resource jupiterFood;
    jupiterFood.type = ResourceType::Food;
    jupiterFood.quantity = 200;
    jupiterFood.minimumRequired = 400;
    jupiterFood.storageCapacity = 1000;
    jupiterFood.importance = 8;
    jupiterFood.productionRate = 30;
    jupiterFood.consumptionRate = 50;

    jupiter.resources.push_back(jupiterFood);


    // Add planets
    galaxy.addPlanet(earth);
    galaxy.addPlanet(mars);
    galaxy.addPlanet(jupiter);

    // Create routes
    Route route1;
    route1.id = 0;
    route1.from = 0;
    route1.to = 1;
    route1.distance = 15;
    route1.travelTime = 10;
    route1.fuelCost = 25;
    route1.risk = 0.10;
    route1.capacity = 500;
    route1.reliability = 0.97;

    Route route2;
    route2.id = 1;
    route2.from = 1;
    route2.to = 2;
    route2.distance = 10;
    route2.travelTime = 8;
    route2.fuelCost = 15;
    route2.risk = 0.05;
    route2.capacity = 300;
    route2.reliability = 0.99;

    // Add routes
    galaxy.addRoute(route1);
    galaxy.addRoute(route2);

    Route route3;
    route3.id = 2;
    route3.from = 0;
    route3.to = 2;
    route3.distance = 20;
    route3.travelTime = 12;
    route3.fuelCost = 30;
    route3.risk = 0.90;
    route3.capacity = 500;
    route3.reliability = 0.60;

    galaxy.addRoute(route3);

    // Display galaxy
    galaxy.displayGalaxy();

    // Shared budget for the primary planning workflow.
    ComputationalBudget systemBudget;
    systemBudget.maxExecutionTimeMs = 5000.0;
    systemBudget.maxExploredNodes = 1000000;
    systemBudget.maxMemoryBytes = 512ULL * 1024 * 1024;
    MetaOptimizer systemOptimizer(systemBudget);

    cout << "\n===== OPTIMAL ROUTE =====\n";

    RouteWeights weights;

    weights.distance = 1.0;
    weights.fuel = 1.0;
    weights.time = 1.0;
    weights.risk = 100.0;
    weights.reliability = 50.0;

    PathResult result = RoutePlanner::findOptimalRoute(
        galaxy, 0, 2, weights, &systemOptimizer);

    if (result.found)
    {
        cout << "Optimal path: ";

        const auto& planets = galaxy.getPlanets();

        for (int i = 0; i < result.path.size(); i++)
        {
            cout << planets[result.path[i]].name;

            if (i < result.path.size() - 1)
                cout << " -> ";
        }

        cout << endl;

        cout << "Total cost: " << result.totalCost << endl;
        cout << "Total distance: " << result.totalDistance << endl;
        cout << "Total fuel: " << result.totalFuel << endl;
        cout << "Total time: " << result.totalTime << endl;
        cout << "Total risk: " << result.totalRisk << endl;
        cout << "Reliability: " << result.totalReliability * 100
            << "%" << endl;
        cout << "Explored nodes: " << result.exploredNodes << endl;
    }
    else
    {
        cout << "No available route found!" << endl;
    }

    cout << "\n===== TEST 2: SHORTEST DISTANCE =====\n";

    RouteWeights distanceWeights;

    distanceWeights.distance = 1.0;
    distanceWeights.fuel = 0.0;
    distanceWeights.time = 0.0;
    distanceWeights.risk = 0.0;
    distanceWeights.reliability = 0.0;

    PathResult distanceResult = RoutePlanner::findOptimalRoute(
        galaxy, 0, 2, distanceWeights);

    if (distanceResult.found)
    {
        cout << "Optimal path: ";

        const auto& planets = galaxy.getPlanets();

        for (int i = 0; i < distanceResult.path.size(); i++)
        {
            cout << planets[distanceResult.path[i]].name;

            if (i < distanceResult.path.size() - 1)
                cout << " -> ";
        }

        cout << endl;
        cout << "Total cost: " << distanceResult.totalCost << endl;
        cout << "Total distance: " << distanceResult.totalDistance << endl;
    }
    else
    {
        cout << "No available route found!" << endl;
    }

    cout << "\n===== TEST 3: BLOCKED ROUTE =====\n";

    galaxy.setRouteAvailability(2, false);

    cout << "Direct route Earth -> Jupiter is blocked!"
        << endl;

    PathResult blockedResult = RoutePlanner::findOptimalRoute(
        galaxy, 0, 2, distanceWeights);

    if (blockedResult.found)
    {
        cout << "Alternative path: ";

        const auto& planets = galaxy.getPlanets();

        for (int i = 0; i < blockedResult.path.size(); i++)
        {
            cout << planets[blockedResult.path[i]].name;

            if (i < blockedResult.path.size() - 1)
                cout << " -> ";
        }

        cout << endl;
        cout << "Total cost: " << blockedResult.totalCost << endl;
        cout << "Total distance: " << blockedResult.totalDistance << endl;
    }
    else
    {
        cout << "No alternative route found!" << endl;
    }

    galaxy.setRouteAvailability(2, true);

    cout << "\n===== RESOURCE ALLOCATION =====\n";

    AllocationResult allocation =
        ResourceAllocator::allocateResources(
            galaxy,
            ResourceType::Food,
            distanceWeights, &systemOptimizer);

    const auto& allPlanets = galaxy.getPlanets();

    for (const ResourceTransfer& transfer : allocation.transfers)
    {
        cout << "\nFrom: "
            << allPlanets[transfer.sourcePlanet].name << endl;

        cout << "To: "
            << allPlanets[transfer.destinationPlanet].name << endl;

        cout << "Resource: Food" << endl;
        cout << "Amount: " << transfer.amount << endl;
        cout << "Transport cost: "
            << transfer.transportCost << endl;
    }

    cout << "\nTotal transferred: "
        << allocation.totalTransferred << endl;

    cout << "Total transport cost: "
        << allocation.totalTransportCost << endl;

    cout << "Remaining deficit: "
        << allocation.remainingDeficit << endl;

    // Predict resource shortages for the next 30 days
    PredictionResult predictionResult =
        ResourcePredictor::predictGalaxy(
            galaxy,
            30.0
        );

    ResourcePredictor::displayResults(
        predictionResult
    );

    // Create spacecrafts
    Spacecraft ship1;
    ship1.id = 0;
    ship1.name = "Explorer";
    ship1.currentLocation = 0;
    ship1.cargoCapacity = 500;
    ship1.fuelCapacity = 100;
    ship1.currentFuel = 100;
    ship1.speed = 1.0;
    ship1.reliability = 0.98;
    ship1.operatingCost = 2;

    Spacecraft ship2;
    ship2.id = 1;
    ship2.name = "Voyager";
    ship2.currentLocation = 0;
    ship2.cargoCapacity = 300;
    ship2.fuelCapacity = 80;
    ship2.currentFuel = 80;
    ship2.speed = 2.0;
    ship2.reliability = 0.95;
    ship2.operatingCost = 3;

    // Emergency spacecraft for proactive supply missions
    Spacecraft ship3;
    ship3.id = 2;
    ship3.name = "Guardian";
    ship3.currentLocation = 0;
    ship3.cargoCapacity = 1000;
    ship3.fuelCapacity = 200;
    ship3.currentFuel = 200;
    ship3.speed = 10.0;
    ship3.reliability = 0.99;
    ship3.operatingCost = 5;
    ship3.availableTime = 0;
    ship3.available = true;

    vector<Spacecraft> spacecrafts = {
        ship1, ship2
    };

    // Create missions
    Mission mission1;
    mission1.id = 0;
    mission1.name = "Food delivery to Mars";
    mission1.origin = 0;
    mission1.destination = 1;
    mission1.cargoType = ResourceType::Food;
    mission1.cargoAmount = 400;
    mission1.deadline = 20;
    mission1.priority = 10;
    mission1.minimumReliability = 0.8;

    Mission mission2;
    mission2.id = 1;
    mission2.name = "Food delivery to Jupiter";
    mission2.origin = 0;
    mission2.destination = 2;
    mission2.cargoType = ResourceType::Food;
    mission2.cargoAmount = 200;
    mission2.deadline = 15;
    mission2.priority = 8;
    mission2.minimumReliability = 0.5;

    Mission mission3;
    mission3.id = 2;
    mission3.name = "Emergency transport";
    mission3.origin = 0;
    mission3.destination = 2;
    mission3.cargoAmount = 1000;
    mission3.deadline = 5;
    mission3.priority = 5;

    vector<Mission> missions = {
        mission1, mission2, mission3
    };

    cout << "\n===== MISSION SCHEDULING =====\n";

    ScheduleResult schedule =
        MissionScheduler::scheduleMissions(
            galaxy,
            spacecrafts,
            missions,
            distanceWeights, &systemOptimizer);

    // Create a separate galaxy for resource planning
    Galaxy planningGalaxy = galaxy;

    double totalReservedResources = 0;

    // Reserve resources for scheduled regular missions
    for (const MissionAssignment& assignment :
        schedule.assignments)
    {
        for (const Mission& mission : missions)
        {
            if (mission.id != assignment.missionId)
                continue;

            if (!planningGalaxy.reserveResource(
                mission.origin,
                mission.cargoType,
                mission.cargoAmount))
            {
                cerr << "Resource reservation failed for mission "
                    << mission.id << endl;

                return 1;
            }

            totalReservedResources += mission.cargoAmount;

            break;
        }
    }

    cout << "\n===== RESOURCE RESERVATION =====\n";

    cout << "Reserved resources: "
        << totalReservedResources << endl;

    // Update spacecraft states after regular missions
    vector<Spacecraft> proactiveSpacecrafts = spacecrafts;

    // Reserve Guardian for proactive emergency deliveries
    proactiveSpacecrafts.push_back(ship3);

    for (const MissionAssignment& assignment :
        schedule.assignments)
    {
        for (Spacecraft& ship : proactiveSpacecrafts)
        {
            if (ship.id == assignment.spacecraftId)
            {
                ship.currentFuel -= assignment.fuelUsed;
                ship.availableTime = assignment.arrivalTime;
                ship.currentLocation = assignment.route.path.back();

                break;
            }
        }
    }

    // Generate and schedule proactive supply missions
    // Recalculate shortages after resource reservations
    PredictionResult updatedPredictions =
        ResourcePredictor::predictGalaxy(
            planningGalaxy,
            30.0
        );

    ProactiveSupplyResult proactiveResult =
        ProactiveSupplyPlanner::planSupplies(
            planningGalaxy,
            updatedPredictions,
            proactiveSpacecrafts,
            distanceWeights,
            30.0,
            10000,
            &systemOptimizer
        );
    ProactiveSupplyPlanner::displayResults(
        proactiveResult
    );
    // Analyze uncertainty for each scheduled mission
    for (const MissionAssignment& assignment :
        schedule.assignments)
    {
        for (const Mission& mission : missions)
        {
            if (mission.id != assignment.missionId)
                continue;

            for (const Spacecraft& ship : spacecrafts)
            {
                if (ship.id != assignment.spacecraftId)
                    continue;

                UncertaintyResult uncertainty =
                    UncertaintyAnalyzer::analyzeMission(
                        mission,
                        ship,
                        assignment.route,
                        assignment.departureTime
                    );

                UncertaintyAnalyzer::displayResults(
                    uncertainty
                );

                break;
            }

            break;
        }
    }

    for (const MissionAssignment& assignment :
        schedule.assignments)
    {
        cout << "\nMission: "
            << missions[assignment.missionId].name << endl;

        cout << "Spacecraft: "
            << spacecrafts[assignment.spacecraftId].name
            << endl;

        cout << "Departure time: "
            << assignment.departureTime << endl;

        cout << "Arrival time: "
            << assignment.arrivalTime << endl;

        cout << "Fuel used: "
            << assignment.fuelUsed << endl;

        cout << "Total cost: "
            << assignment.totalCost << endl;
    }

    cout << "\nUnscheduled missions:\n";

    for (int id : schedule.unscheduledMissions)
    {
        cout << missions[id].name << endl;
    }

    cout << "\nTotal scheduled: "
        << schedule.scheduledCount << endl;

    cout << "Total unscheduled: "
        << schedule.unscheduledCount << endl;

    cout << "Total fuel used: "
        << schedule.totalFuelUsed << endl;

    cout << "Total mission cost: "
        << schedule.totalCost << endl;

    // Create colony facilities
    Facility solar;
    solar.id = 0;
    solar.name = "Solar Power Plant";
    solar.type = FacilityType::EnergyPlant;
    solar.constructionCost = 30;
    solar.resourceImpact = 10;
    solar.populationImpact = 5;
    solar.energyImpact = 40;
    solar.strategicValue = 6;
    solar.constructionTime = 10;

    Facility farm;
    farm.id = 1;
    farm.name = "Farm";
    farm.type = FacilityType::Farm;
    farm.constructionCost = 20;
    farm.resourceImpact = 30;
    farm.populationImpact = 15;
    farm.energyImpact = 0;
    farm.strategicValue = 6;
    farm.constructionTime = 10;

    Facility research;
    research.id = 2;
    research.name = "Research Station";
    research.type = FacilityType::ResearchStation;
    research.constructionCost = 40;
    research.resourceImpact = 20;
    research.populationImpact = 10;
    research.energyImpact = 10;
    research.strategicValue = 52;
    research.constructionTime = 20;

    Facility hospital;
    hospital.id = 3;
    hospital.name = "Hospital";
    hospital.type = FacilityType::Hospital;
    hospital.constructionCost = 50;
    hospital.resourceImpact = 10;
    hospital.populationImpact = 60;
    hospital.energyImpact = 0;
    hospital.strategicValue = 32;
    hospital.constructionTime = 20;

    Facility mining;
    mining.id = 4;
    mining.name = "Mining Facility";
    mining.type = FacilityType::MiningFacility;
    mining.constructionCost = 25;
    mining.resourceImpact = 35;
    mining.populationImpact = 5;
    mining.energyImpact = -5;
    mining.strategicValue = 11;
    mining.constructionTime = 10;

    vector<Facility> facilities = {
        solar, farm, research, hospital, mining
    };

    cout << "\n===== COLONY DEVELOPMENT =====\n";

    int colonyBudget = 100;

    DevelopmentWeights developmentWeights;

    DevelopmentResult development =
        ColonyOptimizer::optimizeDevelopment(
            facilities,
            colonyBudget,
            developmentWeights);

    cout << "Available budget: "
        << colonyBudget << endl;

    cout << "\nSelected facilities:\n";

    for (const Facility& facility :
        development.selectedFacilities)
    {
        cout << "\nFacility: "
            << facility.name << endl;

        cout << "Construction cost: "
            << facility.constructionCost << endl;

        cout << "Benefit: "
            << ColonyOptimizer::calculateBenefit(
                facility, developmentWeights) << endl;
    }

    cout << "\nTotal construction cost: "
        << development.totalCost << endl;

    cout << "Maximum benefit: "
        << development.totalBenefit << endl;

    cout << "Remaining budget: "
        << development.remainingBudget << endl;

    cout << "Total construction time: "
        << development.totalConstructionTime << endl;

    // Replan the primary route after a simulated dynamic event.
    // Use a copy so the original mission schedule remains a pre-event plan.
    Galaxy sharedEventGalaxy = galaxy;
    vector<RoutePlan> sharedPlans;
    ReplanningStatistics sharedReplanning;
    if (result.found && !result.routeIds.empty())
    {
        RoutePlan sharedPlan;
        sharedPlan.id = 0;
        sharedPlan.source = 0;
        sharedPlan.destination = 2;
        sharedPlan.weights = weights;
        sharedPlan.result = result;
        sharedPlans.push_back(sharedPlan);
        IncrementalReplanner sharedReplanner;
        sharedReplanner.buildIndex(sharedPlans);
        DynamicEvent sharedEvent;
        sharedEvent.type = EventType::RouteBlocked;
        sharedEvent.routeId = result.routeIds.front();
        if (sharedEventGalaxy.setRouteAvailability(sharedEvent.routeId, false))
        {
            sharedReplanning = sharedReplanner.replanIndexedRoutes(
                sharedEventGalaxy, sharedPlans, sharedEvent,
                nullptr, &systemOptimizer);
        }
    }
    const auto systemStats = systemOptimizer.getStatistics();
    cout << "\n===== SHARED SYSTEM BUDGET =====\n";
    cout << "Pending route plans (not executable): "
        << sharedReplanning.pendingPlans << endl;
    cout << "Allocation interrupted: " << allocation.budgetExceeded << endl;
    cout << "Scheduling interrupted: " << schedule.budgetExceeded << endl;
    cout << "Proactive planning interrupted: " << proactiveResult.budgetExceeded << endl;
    systemOptimizer.displayStatistics();

    // Prepare civilization performance indicators
    CivilizationMetrics civilizationMetrics;

    // Normalize indicators to the interval [0, 1]
    auto normalizeScore = [](double value)
        {
            if (value < 0.0)
                return 0.0;

            if (value > 1.0)
                return 1.0;

            return value;
        };

    // Calculate projected resource security
    civilizationMetrics.resourceSecurity =
        proactiveResult.totalRequiredSupply > 0
        ? normalizeScore(
            1.0 - proactiveResult.remainingShortage /
            proactiveResult.totalRequiredSupply)
        : 1.0;

    // Combine regular and proactive mission statistics
    int totalScheduledMissions =
        schedule.scheduledCount +
        proactiveResult.schedule.scheduledCount;

    int totalUnscheduledMissions =
        schedule.unscheduledCount +
        proactiveResult.schedule.unscheduledCount;

    int totalEvaluatedMissions =
        totalScheduledMissions +
        totalUnscheduledMissions;

    // Estimate mission scheduling success
    if (totalEvaluatedMissions > 0)
    {
        civilizationMetrics.missionSuccess =
            static_cast<double>(totalScheduledMissions) /
            totalEvaluatedMissions;

        civilizationMetrics.missionFailures =
            static_cast<double>(totalUnscheduledMissions) /
            totalEvaluatedMissions;
    }

    // Estimate average mission failure risk
    double accumulatedMissionRisk = 0.0;
    int evaluatedAssignments = 0;

    auto accumulateMissionRisk =
        [&](const ScheduleResult& missionSchedule)
        {
            for (const auto& assignment :
                missionSchedule.assignments)
            {
                for (const auto& ship : proactiveSpacecrafts)
                {
                    if (ship.id == assignment.spacecraftId)
                    {
                        accumulatedMissionRisk +=
                            1.0 - normalizeScore(
                                ship.reliability *
                                assignment.route.totalReliability);

                        evaluatedAssignments++;
                        break;
                    }
                }
            }
        };

    accumulateMissionRisk(schedule);
    accumulateMissionRisk(proactiveResult.schedule);

    if (evaluatedAssignments > 0)
    {
        civilizationMetrics.risk =
            accumulatedMissionRisk / evaluatedAssignments;
    }
    // Evaluate infrastructure development indicators
    double totalEconomicPotential = 0.0;
    double selectedEconomicPotential = 0.0;

    int availableResearchStations = 0;
    int selectedResearchStations = 0;

    int availableSpaceports = 0;
    int selectedSpaceports = 0;

    // Calculate available development potential
    for (const Facility& facility : facilities)
    {
        if (facility.type == FacilityType::Factory ||
            facility.type == FacilityType::MiningFacility ||
            facility.type == FacilityType::Farm)
        {
            if (facility.resourceImpact > 0)
                totalEconomicPotential += facility.resourceImpact;
        }

        if (facility.type == FacilityType::ResearchStation)
            availableResearchStations++;

        if (facility.type == FacilityType::Spaceport)
            availableSpaceports++;
    }

    // Evaluate selected infrastructure
    for (const Facility& facility :
        development.selectedFacilities)
    {
        if (facility.type == FacilityType::Factory ||
            facility.type == FacilityType::MiningFacility ||
            facility.type == FacilityType::Farm)
        {
            if (facility.resourceImpact > 0)
                selectedEconomicPotential += facility.resourceImpact;
        }

        if (facility.type == FacilityType::ResearchStation)
            selectedResearchStations++;

        if (facility.type == FacilityType::Spaceport)
            selectedSpaceports++;
    }

    // Estimate economic development
    civilizationMetrics.economicGrowth =
        totalEconomicPotential > 0
        ? normalizeScore(
            selectedEconomicPotential /
            totalEconomicPotential)
        : 0.0;

    // Estimate scientific development
    civilizationMetrics.scientificProgress =
        availableResearchStations > 0
        ? normalizeScore(
            static_cast<double>(selectedResearchStations) /
            availableResearchStations)
        : 0.0;

    // Estimate territorial expansion potential
    civilizationMetrics.territorialExpansion =
        availableSpaceports > 0
        ? normalizeScore(
            static_cast<double>(selectedSpaceports) /
            availableSpaceports)
        : 0.0;

    // Identify planets with critical resource shortages
    unordered_set<int> criticalPlanets;

    for (const auto& prediction : updatedPredictions.predictions)
    {
        if (prediction.level == ShortageLevel::Critical)
        {
            criticalPlanets.insert(prediction.planetId);
        }
    }

    // Calculate population exposed to critical shortages
    double totalPopulation = 0.0;
    double populationAtRisk = 0.0;

    for (const Planet& planet : planningGalaxy.getPlanets())
    {
        totalPopulation += planet.population;

        if (criticalPlanets.count(planet.id) > 0)
        {
            populationAtRisk += planet.population;
        }
    }

    // Estimate population protection
    civilizationMetrics.populationSurvival =
        totalPopulation > 0
        ? normalizeScore(
            1.0 - populationAtRisk / totalPopulation)
        : 0.0;

    // Estimate resource waste caused by storage overflow
    double projectedResources = 0.0;
    double projectedWaste = 0.0;

    for (const Planet& planet : planningGalaxy.getPlanets())
    {
        for (const Resource& resource : planet.resources)
        {
            double futureQuantity =
                resource.quantity +
                (resource.productionRate -
                    resource.consumptionRate) * 30.0;

            if (futureQuantity < 0)
                futureQuantity = 0;

            projectedResources += futureQuantity;

            if (futureQuantity > resource.storageCapacity)
            {
                projectedWaste +=
                    futureQuantity - resource.storageCapacity;
            }
        }
    }

    civilizationMetrics.resourceWaste =
        projectedResources > 0
        ? normalizeScore(
            projectedWaste / projectedResources)
        : 0.0;

    // Calculate fuel consumption relative to initial fuel
    double totalAvailableFuel = 0.0;

    for (const Spacecraft& ship : spacecrafts)
    {
        totalAvailableFuel += ship.currentFuel;
    }

    // Include the emergency spacecraft's initial fuel
    totalAvailableFuel += ship3.currentFuel;

    double totalConsumedFuel =
        schedule.totalFuelUsed +
        proactiveResult.schedule.totalFuelUsed;

    civilizationMetrics.energyConsumption =
        totalAvailableFuel > 0
        ? normalizeScore(
            totalConsumedFuel / totalAvailableFuel)
        : 0.0;

    // Calculate total scheduled transportation cost
    double civilizationTransportCost =
        schedule.totalCost +
        proactiveResult.schedule.totalCost;

    // Configurable transportation cost reference
    const double transportCostReference = 1000.0;

    civilizationMetrics.transportationCost =
        normalizeScore(
            civilizationTransportCost /
            transportCostReference);

    // Calculate measured prediction and supply planning time
    double civilizationPlanningTime =
        systemStats.executionTimeMs;

    // Computational time reference in milliseconds
    const double computationTimeReference = 1000.0;

    civilizationMetrics.computationalCost =
        normalizeScore(
            civilizationPlanningTime /
            computationTimeReference);

    // Calculate the final civilization score
    CivilizationScoreResult civilizationResult =
        CivilizationScore::calculate(
            civilizationMetrics
        );

    // Display civilization evaluation
    CivilizationScore::displayResults(
        civilizationMetrics,
        civilizationResult
    );

    // Test advanced dynamic events on an independent galaxy
    cout << "\n===== ADVANCED DYNAMIC EVENTS TEST =====\n";

    Galaxy dynamicTestGalaxy = galaxy;
    EventManager dynamicTestManager;

    // Test 1: Pirate attack
    DynamicEvent pirateEvent;
    pirateEvent.id = 100;
    pirateEvent.type = EventType::PirateAttack;
    pirateEvent.routeId = 0;
    pirateEvent.value = 0.30;
    pirateEvent.description = "Pirate attack near Mars";

    bool piratePassed =
        dynamicTestManager.applyEvent(
            dynamicTestGalaxy, pirateEvent);

    // Test 2: Resource production decrease
    DynamicEvent productionEvent;
    productionEvent.id = 101;
    productionEvent.type =
        EventType::ResourceProductionDecrease;

    productionEvent.planetId = 0;
    productionEvent.resourceType = ResourceType::Food;
    productionEvent.value = 0.50;

    bool productionPassed =
        dynamicTestManager.applyEvent(
            dynamicTestGalaxy, productionEvent);

    // Test 3: Population increase
    DynamicEvent populationEvent;
    populationEvent.id = 102;
    populationEvent.type = EventType::PopulationIncrease;
    populationEvent.planetId = 1;
    populationEvent.value = 0.20;

    bool populationPassed =
        dynamicTestManager.applyEvent(
            dynamicTestGalaxy, populationEvent);

    // Test 4: Resource unavailable
    DynamicEvent unavailableEvent;
    unavailableEvent.id = 103;
    unavailableEvent.type = EventType::ResourceUnavailable;
    unavailableEvent.planetId = 2;
    unavailableEvent.resourceType = ResourceType::Food;

    bool unavailablePassed =
        dynamicTestManager.applyEvent(
            dynamicTestGalaxy, unavailableEvent);

    // Verify actual changes
    const auto& testPlanets =
        dynamicTestGalaxy.getPlanets();

    piratePassed = piratePassed &&
        std::abs(dynamicTestGalaxy.getAdjacencyList()[0][0].risk
            - 0.40) < 1e-9;

    productionPassed = productionPassed &&
        std::abs(testPlanets[0].resources[0].productionRate
            - 50.0) < 1e-9;

    populationPassed = populationPassed &&
        testPlanets[1].population ==
        static_cast<decltype(testPlanets[1].population)>(
            galaxy.getPlanets()[1].population * 1.2L) &&
        std::abs(testPlanets[1].resources[0].consumptionRate
            - 96.0) < 1e-9;

    unavailablePassed = unavailablePassed &&
        testPlanets[2].resources[0].quantity == 0 &&
        testPlanets[2].resources[0].productionRate == 0;

    // Display validation results
    cout << "\nPirate attack: "
        << (piratePassed ? "PASSED" : "FAILED") << endl;

    cout << "Production decrease: "
        << (productionPassed ? "PASSED" : "FAILED") << endl;

    cout << "Population increase: "
        << (populationPassed ? "PASSED" : "FAILED") << endl;

    cout << "Resource unavailable: "
        << (unavailablePassed ? "PASSED" : "FAILED") << endl;

    cout << "Overall event validation: "
        << (piratePassed && productionPassed &&
            populationPassed && unavailablePassed
            ? "PASSED" : "FAILED") << endl;

    // Recalculate shortages after dynamic events
    PredictionResult dynamicPredictions =
        ResourcePredictor::predictGalaxy(
            dynamicTestGalaxy, 30.0);

    ResourcePredictor::displayResults(
        dynamicPredictions);

    // Test incremental replanning after a route risk increase
    cout << "\n===== RISK-BASED REPLANNING TEST =====\n";

    Galaxy riskTestGalaxy = galaxy;

    RouteWeights riskTestWeights;

    riskTestWeights.distance = 1.0;
    riskTestWeights.fuel = 0.0;
    riskTestWeights.time = 0.0;
    riskTestWeights.risk = 100.0;
    riskTestWeights.reliability = 0.0;

    RoutePlan riskPlan;
    riskPlan.id = 1;
    riskPlan.source = 0;
    riskPlan.destination = 2;
    riskPlan.weights = riskTestWeights;

    riskPlan.result = RoutePlanner::findOptimalRoute(
        riskTestGalaxy,
        riskPlan.source,
        riskPlan.destination,
        riskPlan.weights
    );

    vector<RoutePlan> riskPlans = { riskPlan };

    IncrementalReplanner riskReplanner;
    riskReplanner.buildIndex(riskPlans);

    // Increase the risk of the Earth-Mars route
    DynamicEvent riskEvent;
    riskEvent.id = 104;
    riskEvent.type = EventType::RouteRiskIncrease;
    riskEvent.routeId = 0;
    riskEvent.value = 0.90;
    riskEvent.description = "Critical route risk increase";

    EventManager riskEventManager;

    bool riskApplied = riskEventManager.applyEvent(
        riskTestGalaxy,
        riskEvent
    );

    ReplanningStatistics riskStats =
        riskReplanner.replanIndexedRoutes(
            riskTestGalaxy,
            riskPlans,
            riskEvent
        );

    // Compare against a fresh optimal route
    PathResult expectedRiskRoute =
        RoutePlanner::findOptimalRoute(
            riskTestGalaxy,
            0,
            2,
            riskTestWeights
        );

    bool riskReplanningPassed =
        riskApplied &&
        riskStats.affectedPlans == 1 &&
        riskStats.replannedRoutes == 1 &&
        riskPlans[0].result.found &&
        expectedRiskRoute.found &&
        riskPlans[0].result.routeIds !=
        riskPlan.result.routeIds &&
        std::abs(
            riskPlans[0].result.totalCost -
            expectedRiskRoute.totalCost
        ) < 1e-9;

    cout << "Original route cost: "
        << riskPlan.result.totalCost << endl;

    cout << "Updated route cost: "
        << riskPlans[0].result.totalCost << endl;

    cout << "Affected plans: "
        << riskStats.affectedPlans << endl;

    cout << "Replanned routes: "
        << riskStats.replannedRoutes << endl;

    cout << "Risk-based replanning: "
        << (riskReplanningPassed ? "PASSED" : "FAILED")
        << endl;

    cout << "\n===== RESOURCE ALLOCATION BUDGET TEST =====\n";

    // Test resource allocation with a sufficient budget
    ComputationalBudget allocationBudget;

    allocationBudget.maxExecutionTimeMs = 5000.0;
    allocationBudget.maxExploredNodes = 1000;

    MetaOptimizer allocationOptimizer(allocationBudget);

    AllocationResult budgetAllocation =
        ResourceAllocator::allocateResources(
            galaxy,
            ResourceType::Food,
            distanceWeights,
            &allocationOptimizer
        );

    cout << "Total allocated resources: "
        << budgetAllocation.totalTransferred << endl;

    cout << "Remaining deficit: "
        << budgetAllocation.remainingDeficit << endl;

    cout << "Normal allocation test: "
        << (!budgetAllocation.budgetExceeded &&
            budgetAllocation.totalTransferred > 0
            ? "PASSED" : "FAILED")
        << endl;

    allocationOptimizer.displayStatistics();

    // Test allocation with a restricted node budget
    ComputationalBudget restrictedAllocationBudget;

    restrictedAllocationBudget.maxExecutionTimeMs = 5000.0;
    restrictedAllocationBudget.maxExploredNodes = 1;

    MetaOptimizer restrictedAllocationOptimizer(
        restrictedAllocationBudget
    );

    AllocationResult restrictedAllocation =
        ResourceAllocator::allocateResources(
            galaxy,
            ResourceType::Food,
            distanceWeights,
            &restrictedAllocationOptimizer
        );

    cout << "\n===== RESTRICTED ALLOCATION TEST =====\n";

    cout << "Total allocated resources: "
        << restrictedAllocation.totalTransferred << endl;

    cout << "Remaining deficit: "
        << restrictedAllocation.remainingDeficit << endl;

    cout << "Budget interruption test: "
        << (restrictedAllocation.budgetExceeded &&
            restrictedAllocationOptimizer
            .getStatistics().exploredNodes <= 1
            ? "PASSED" : "FAILED")
        << endl;

    restrictedAllocationOptimizer.displayStatistics();

    cout << "\n===== MISSION SCHEDULER BUDGET TEST =====\n";

    // Test scheduling with a sufficient computational budget
    ComputationalBudget schedulingBudget;

    schedulingBudget.maxExecutionTimeMs = 5000.0;
    schedulingBudget.maxExploredNodes = 1000;

    MetaOptimizer schedulingOptimizer(schedulingBudget);

    ScheduleResult budgetSchedule =
        MissionScheduler::scheduleMissions(
            galaxy,
            spacecrafts,
            missions,
            distanceWeights,
            &schedulingOptimizer
        );

    cout << "Scheduled missions: "
        << budgetSchedule.scheduledCount << endl;

    cout << "Unscheduled missions: "
        << budgetSchedule.unscheduledCount << endl;

    cout << "Normal scheduling test: "
        << (!budgetSchedule.budgetExceeded &&
            budgetSchedule.scheduledCount == schedule.scheduledCount &&
            budgetSchedule.unscheduledCount == schedule.unscheduledCount
            ? "PASSED" : "FAILED")
        << endl;

    schedulingOptimizer.displayStatistics();

    // Test scheduling with a restricted node budget
    ComputationalBudget restrictedSchedulingBudget;

    restrictedSchedulingBudget.maxExecutionTimeMs = 5000.0;
    restrictedSchedulingBudget.maxExploredNodes = 1;

    MetaOptimizer restrictedSchedulingOptimizer(
        restrictedSchedulingBudget
    );

    ScheduleResult restrictedSchedule =
        MissionScheduler::scheduleMissions(
            galaxy,
            spacecrafts,
            missions,
            distanceWeights,
            &restrictedSchedulingOptimizer
        );

    cout << "\n===== RESTRICTED SCHEDULING TEST =====\n";

    cout << "Scheduled missions: "
        << restrictedSchedule.scheduledCount << endl;

    cout << "Unscheduled missions: "
        << restrictedSchedule.unscheduledCount << endl;

    cout << "Scheduling interruption test: "
        << (restrictedSchedule.budgetExceeded &&
            restrictedSchedulingOptimizer
            .getStatistics().exploredNodes <= 1 &&
            restrictedSchedule.scheduledCount +
            restrictedSchedule.unscheduledCount == missions.size()
            ? "PASSED" : "FAILED")
        << endl;

    restrictedSchedulingOptimizer.displayStatistics();

    // Test computational budget management
    cout << "\n===== COMPUTATIONAL BUDGET TEST =====\n";

    {
        AdvancedRoutePlanner budgetPlanner;
        budgetPlanner.buildReverseGraph(galaxy);

        ComputationalBudget testBudget;
        testBudget.maxExecutionTimeMs = 5000.0;
        testBudget.maxExploredNodes = 1000;

        MetaOptimizer optimizer(testBudget);

        PathResult budgetPath =
            budgetPlanner.findAdaptiveRoute(
                galaxy,
                0,
                2,
                distanceWeights,
                &optimizer
            );

        cout << "Route found: "
            << (budgetPath.found ? "YES" : "NO")
            << "\n";

        optimizer.displayStatistics();

        // Test interruption caused by the node limit
        ComputationalBudget strictBudget;
        strictBudget.maxExecutionTimeMs = 5000.0;
        strictBudget.maxExploredNodes = 1;

        MetaOptimizer strictOptimizer(strictBudget);

        PathResult interruptedPath =
            RoutePlanner::findOptimalRoute(
                galaxy,
                0,
                2,
                distanceWeights,
                &strictOptimizer
            );

        cout << "\n===== NODE LIMIT TEST =====\n";

        cout << "Interruption test: "
            << (interruptedPath.budgetExceeded &&
                !interruptedPath.found &&
                interruptedPath.exploredNodes == 1
                ? "PASSED" : "FAILED")
            << "\n";

        strictOptimizer.displayStatistics();

        // Test interruption caused by the time limit
        ComputationalBudget timeBudget;
        timeBudget.maxExecutionTimeMs = 0.0;
        timeBudget.maxExploredNodes = 1000;

        MetaOptimizer timeOptimizer(timeBudget);

        PathResult timedPath =
            budgetPlanner.findBidirectionalRoute(
                galaxy,
                0,
                2,
                distanceWeights,
                &timeOptimizer
            );

        cout << "\n===== TIME LIMIT TEST =====\n";

        cout << "Interruption test: "
            << (timedPath.budgetExceeded &&
                !timedPath.found &&
                timedPath.exploredNodes == 0
                ? "PASSED" : "FAILED")
            << "\n";

        timeOptimizer.displayStatistics();

        // Test node budget during bidirectional search
        ComputationalBudget bidirectionalBudget;
        bidirectionalBudget.maxExecutionTimeMs = 5000.0;
        bidirectionalBudget.maxExploredNodes = 1;

        MetaOptimizer bidirectionalOptimizer(
            bidirectionalBudget
        );

        PathResult bidirectionalPath =
            budgetPlanner.findBidirectionalRoute(
                galaxy,
                0,
                2,
                distanceWeights,
                &bidirectionalOptimizer
            );

        cout << "\n===== BIDIRECTIONAL BUDGET TEST =====\n";

        cout << "Node budget respected: "
            << (bidirectionalPath.exploredNodes <= 1 &&
                bidirectionalOptimizer.getStatistics().exploredNodes ==
                static_cast<size_t>(bidirectionalPath.exploredNodes)
                ? "PASSED" : "FAILED")
            << "\n";

        cout << "Search interrupted: "
            << (bidirectionalPath.budgetExceeded ? "YES" : "NO")
            << "\n";

        bidirectionalOptimizer.displayStatistics();
    }

    cout << "\n===== ADVANCED DYNAMIC EVENT TESTS =====\n";

    // Use independent copies to preserve the original simulation
    Galaxy eventTestGalaxy = galaxy;
    vector<Spacecraft> eventTestShips = spacecrafts;
    vector<Mission> eventTestMissions = missions;

    EventManager advancedEventManager;

    int passedEventTests = 0;
    const int totalEventTests = 5;

    // Test 1: Spacecraft destruction
    DynamicEvent destructionEvent;

    destructionEvent.id = 100;
    destructionEvent.type = EventType::SpacecraftDestroyed;
    destructionEvent.spacecraftId = eventTestShips.at(0).id;
    destructionEvent.description = "Spacecraft destroyed";

    bool destructionPassed =
        advancedEventManager.applyEvent(
            eventTestGalaxy,
            destructionEvent,
            eventTestShips,
            eventTestMissions
        )
        && !eventTestShips.at(0).available
        && eventTestShips.at(0).reliability == 0.0
        && eventTestShips.at(0).currentFuel == 0.0;

    if (destructionPassed)
        passedEventTests++;

    cout << "Spacecraft destruction test: "
        << (destructionPassed ? "PASSED" : "FAILED")
        << endl;

    // Test 2: Spacecraft mechanical failure
    DynamicEvent failureEvent;

    failureEvent.id = 101;
    failureEvent.type = EventType::SpacecraftFailure;
    failureEvent.spacecraftId = eventTestShips.at(1).id;
    failureEvent.description = "Mechanical failure";

    bool failurePassed =
        advancedEventManager.applyEvent(
            eventTestGalaxy,
            failureEvent,
            eventTestShips,
            eventTestMissions
        )
        && !eventTestShips.at(1).available;

    if (failurePassed)
        passedEventTests++;

    cout << "Spacecraft failure test: "
        << (failurePassed ? "PASSED" : "FAILED")
        << endl;

    // Test 3: Emergency resource request
    DynamicEvent emergencyEvent;

    emergencyEvent.id = 102;
    emergencyEvent.type = EventType::EmergencyResourceRequest;
    emergencyEvent.sourcePlanet = 0;
    emergencyEvent.destinationPlanet = 1;
    emergencyEvent.missionId = 20000;
    emergencyEvent.resourceType = ResourceType::Medicine;
    emergencyEvent.value = 100;
    emergencyEvent.eventTime = 5.0;
    emergencyEvent.description = "Emergency medicine request";

    size_t previousMissionCount = eventTestMissions.size();

    bool emergencyPassed =
        advancedEventManager.applyEvent(
            eventTestGalaxy,
            emergencyEvent,
            eventTestShips,
            eventTestMissions
        )
        && eventTestMissions.size() == previousMissionCount + 1
        && eventTestMissions.back().id == 20000
        && eventTestMissions.back().priority == 100
        && eventTestMissions.back().cargoAmount == 100
        && eventTestMissions.back().deadline == 29.0
        && eventTestMissions.back().cargoType == ResourceType::Medicine;

    if (emergencyPassed)
        passedEventTests++;

    cout << "Emergency resource request test: "
        << (emergencyPassed ? "PASSED" : "FAILED")
        << endl;

    // Test 4: New high-priority mission
    DynamicEvent priorityEvent;

    priorityEvent.id = 103;
    priorityEvent.type = EventType::NewHighPriorityMission;
    priorityEvent.sourcePlanet = 0;
    priorityEvent.destinationPlanet = 2;
    priorityEvent.missionId = 20001;
    priorityEvent.resourceType = ResourceType::Food;
    priorityEvent.value = 150;
    priorityEvent.eventTime = 10.0;
    priorityEvent.description = "Urgent supply mission";

    previousMissionCount = eventTestMissions.size();

    bool priorityPassed =
        advancedEventManager.applyEvent(
            eventTestGalaxy,
            priorityEvent,
            eventTestShips,
            eventTestMissions
        )
        && eventTestMissions.size() == previousMissionCount + 1
        && eventTestMissions.back().id == 20001
        && eventTestMissions.back().priority == 90
        && eventTestMissions.back().cargoAmount == 150
        && eventTestMissions.back().deadline == 58.0;

    if (priorityPassed)
        passedEventTests++;

    cout << "High-priority mission test: "
        << (priorityPassed ? "PASSED" : "FAILED")
        << endl;

    // Test 5: Discovery of a new colony
    int previousPlanetCount = eventTestGalaxy.getPlanetCount();

    DynamicEvent colonyEvent;

    colonyEvent.id = 104;
    colonyEvent.type = EventType::NewColonyDiscovered;
    colonyEvent.planetId = previousPlanetCount;
    colonyEvent.description = "New colony discovered";

    bool colonyPassed =
        advancedEventManager.applyEvent(
            eventTestGalaxy,
            colonyEvent,
            eventTestShips,
            eventTestMissions
        )
        && eventTestGalaxy.getPlanetCount() == previousPlanetCount + 1
        && eventTestGalaxy.getPlanets().back().id == previousPlanetCount
        && eventTestGalaxy.getPlanets().back().locationType == LocationType::Colony
        && eventTestGalaxy.getAdjacencyList().size() ==
        static_cast<size_t>(previousPlanetCount + 1);

    if (colonyPassed)
        passedEventTests++;

    cout << "New colony discovery test: "
        << (colonyPassed ? "PASSED" : "FAILED")
        << endl;

    // Display final dynamic event test results
    cout << "\n===== DYNAMIC EVENT TEST SUMMARY =====\n";

    cout << "Passed tests: "
        << passedEventTests << "/" << totalEventTests << endl;

    cout << "Overall result: "
        << (passedEventTests == totalEventTests
            ? "ALL TESTS PASSED"
            : "SOME TESTS FAILED")
        << endl;

    cout << "\n===== MISSION REPLANNING TEST =====\n";

    // Independent copies for dynamic mission testing
    Galaxy missionTestGalaxy = galaxy;

    vector<Spacecraft> missionTestShips = spacecrafts;
    vector<Mission> missionTestMissions = missions;

    // Generate the initial mission schedule
    ScheduleResult initialMissionSchedule =
        MissionScheduler::scheduleMissions(
            missionTestGalaxy,
            missionTestShips,
            missionTestMissions,
            distanceWeights
        );

    if (!initialMissionSchedule.assignments.empty())
    {
        // Simulate spacecraft failure before departure
        DynamicEvent missionFailureEvent;

        missionFailureEvent.id = 300;
        missionFailureEvent.type = EventType::SpacecraftFailure;

        missionFailureEvent.spacecraftId =
            initialMissionSchedule.assignments.front().spacecraftId;

        missionFailureEvent.eventTime = 0.0;

        missionFailureEvent.description =
            "Spacecraft failure before mission departure";

        // Add a reserve spacecraft for emergency recovery
        Spacecraft reserveShip;

        reserveShip.id = 99999;
        reserveShip.name = "Emergency Recovery Ship";

        reserveShip.currentLocation =
            initialMissionSchedule.assignments.front()
            .route.path.front();

        reserveShip.cargoCapacity = 10000;
        reserveShip.fuelCapacity = 10000;
        reserveShip.currentFuel = 10000;

        reserveShip.speed = 10.0;
        reserveShip.reliability = 1.0;
        reserveShip.operatingCost = 2.0;

        reserveShip.availableTime = 0.0;
        reserveShip.available = true;

        missionTestShips.push_back(reserveShip);

        EventManager missionEventManager;

        bool eventApplied = missionEventManager.applyEvent(
            missionTestGalaxy,
            missionFailureEvent,
            missionTestShips,
            missionTestMissions
        );

        if (eventApplied)
        {
            MissionReplanningResult missionReplanResult =
                MissionReplanner::replanMissions(
                    missionTestGalaxy,
                    missionTestShips,
                    missionTestMissions,
                    initialMissionSchedule,
                    missionFailureEvent,
                    distanceWeights
                );

            MissionReplanner::displayResults(
                missionReplanResult
            );

            // Verify that the failed spacecraft is not reused
            bool validReplanning = true;

            for (const auto& assignment :
                missionReplanResult.updatedSchedule.assignments)
            {
                if (assignment.spacecraftId ==
                    missionFailureEvent.spacecraftId)
                {
                    validReplanning = false;
                    break;
                }
            }

            cout << "\nMission replanning test: "
                << (validReplanning &&
                    missionReplanResult.statistics.affectedMissions > 0 &&
                    missionReplanResult.statistics.replannedMissions > 0
                    ? "PASSED" : "FAILED")
                << endl;
        }
        else
        {
            cout << "Mission replanning test: FAILED\n";
        }
    }
    else
    {
        cout << "Mission replanning test: FAILED - No assignments\n";
    }

    // Test proactive supply planning under computational budgets
    cout << "\n===== PROACTIVE SUPPLY BUDGET TESTS =====\n";

    {
        PredictionResult budgetPredictions =
            ResourcePredictor::predictGalaxy(galaxy, 30.0);

        // Test 1: Sufficient computational budget
        ComputationalBudget normalBudget;
        normalBudget.maxExecutionTimeMs = 5000.0;
        normalBudget.maxExploredNodes = 1000;

        MetaOptimizer normalOptimizer(normalBudget);

        ProactiveSupplyResult normalResult =
            ProactiveSupplyPlanner::planSupplies(
                galaxy,
                budgetPredictions,
                spacecrafts,
                distanceWeights,
                30.0,
                10000,
                &normalOptimizer
            );

        bool normalPassed =
            !normalResult.budgetExceeded &&
            normalResult.totalScheduledSupply > 0 &&
            normalResult.totalScheduledSupply <=
            normalResult.totalRequiredSupply;

        cout << "\n--- Normal Budget Test ---\n";

        cout << "Required supply: "
            << normalResult.totalRequiredSupply << endl;

        cout << "Scheduled supply: "
            << normalResult.totalScheduledSupply << endl;

        cout << "Remaining shortage: "
            << normalResult.remainingShortage << endl;

        cout << "Test: "
            << (normalPassed ? "PASSED" : "FAILED")
            << endl;

        normalOptimizer.displayStatistics();

        // Test 2: Restricted computational budget
        ComputationalBudget restrictedBudget;
        restrictedBudget.maxExecutionTimeMs = 5000.0;
        restrictedBudget.maxExploredNodes = 1;

        MetaOptimizer restrictedOptimizer(restrictedBudget);

        ProactiveSupplyResult restrictedResult =
            ProactiveSupplyPlanner::planSupplies(
                galaxy,
                budgetPredictions,
                spacecrafts,
                distanceWeights,
                30.0,
                10000,
                &restrictedOptimizer
            );

        bool restrictedPassed =
            restrictedResult.budgetExceeded &&
            restrictedResult.totalScheduledSupply == 0 &&
            restrictedResult.totalRequiredSupply ==
            normalResult.totalRequiredSupply &&
            restrictedResult.remainingShortage ==
            restrictedResult.totalRequiredSupply &&
            restrictedResult.uncoveredShortages ==
            restrictedResult.shortagesAnalyzed &&
            restrictedOptimizer.getStatistics().exploredNodes <= 1;

        cout << "\n--- Restricted Budget Test ---\n";

        cout << "Required supply: "
            << restrictedResult.totalRequiredSupply << endl;

        cout << "Scheduled supply: "
            << restrictedResult.totalScheduledSupply << endl;

        cout << "Remaining shortage: "
            << restrictedResult.remainingShortage << endl;

        cout << "Test: "
            << (restrictedPassed ? "PASSED" : "FAILED")
            << endl;

        restrictedOptimizer.displayStatistics();
    }

    // Validate incremental replanning under computational budgets
    cout << "\n===== REPLANNING BUDGET TESTS =====\n";

    {
        Galaxy testGalaxy = galaxy;

        RoutePlan testPlan;
        testPlan.id = 0;
        testPlan.source = 0;
        testPlan.destination = 1;
        testPlan.weights = distanceWeights;

        testPlan.result = RoutePlanner::findOptimalRoute(
            testGalaxy, 0, 1, distanceWeights
        );

        if (testPlan.result.found &&
            !testPlan.result.routeIds.empty())
        {
            DynamicEvent testEvent;
            testEvent.type = EventType::RouteBlocked;
            testEvent.routeId = testPlan.result.routeIds.front();

            testGalaxy.setRouteAvailability(
                testEvent.routeId, false
            );

            for (int method = 0; method < 2; method++)
            {
                for (int restricted = 0; restricted < 2; restricted++)
                {
                    vector<RoutePlan> testPlans = { testPlan };

                    IncrementalReplanner replanner;
                    replanner.buildIndex(testPlans);

                    ComputationalBudget budget;
                    budget.maxExecutionTimeMs = 5000.0;
                    budget.maxExploredNodes =
                        restricted ? 1 : 1000;

                    MetaOptimizer optimizer(budget);

                    ReplanningStatistics stats;

                    if (method == 0)
                    {
                        stats =
                            IncrementalReplanner::replanAffectedRoutes(
                                testGalaxy,
                                testPlans,
                                testEvent,
                                &optimizer
                            );
                    }
                    else
                    {
                        stats = replanner.replanIndexedRoutes(
                            testGalaxy,
                            testPlans,
                            testEvent,
                            nullptr,
                            &optimizer
                        );
                    }

                    bool passed;

                    if (restricted)
                    {
                        passed =
                            stats.budgetExceeded &&
                            stats.pendingPlans == 1 &&
                            stats.failedRoutes == 0 &&
                            stats.replannedRoutes == 0 &&
                            testPlans[0].result.routeIds ==
                            testPlan.result.routeIds &&
                            optimizer.getStatistics().exploredNodes <= 1;
                    }
                    else
                    {
                        passed =
                            !stats.budgetExceeded &&
                            stats.affectedPlans == 1 &&
                            stats.pendingPlans == 0 &&
                            stats.replannedRoutes +
                            stats.failedRoutes == 1;
                    }

                    cout << "\nMethod: "
                        << (method == 0 ? "Selective" : "Indexed")
                        << endl;

                    cout << "Budget: "
                        << (restricted ? "Restricted" : "Normal")
                        << endl;

                    cout << "Affected plans: "
                        << stats.affectedPlans << endl;

                    cout << "Replanned routes: "
                        << stats.replannedRoutes << endl;

                    cout << "Failed routes: "
                        << stats.failedRoutes << endl;

                    cout << "Pending plans: "
                        << stats.pendingPlans << endl;

                    cout << "Test: "
                        << (passed ? "PASSED" : "FAILED")
                        << endl;

                    optimizer.displayStatistics();
                }
            }
        }
        else
        {
            cout << "Replanning budget tests: FAILED - Invalid test path\n";
        }
    }

    cout << "\n===== INCREMENTAL RE-PLANNING =====\n";

    // Use a separate galaxy for testing
    Galaxy eventGalaxy = galaxy;

    // Optimize routes based on distance
    RouteWeights eventWeights;

    eventWeights.distance = 1.0;
    eventWeights.fuel = 0;
    eventWeights.time = 0;
    eventWeights.risk = 0;
    eventWeights.reliability = 0;

    // Create three route plans
    vector<RoutePlan> routePlans;

    RoutePlan plan1;
    plan1.id = 1;
    plan1.source = 0;
    plan1.destination = 2;
    plan1.weights = eventWeights;

    RoutePlan plan2;
    plan2.id = 2;
    plan2.source = 0;
    plan2.destination = 1;
    plan2.weights = eventWeights;

    RoutePlan plan3;
    plan3.id = 3;
    plan3.source = 1;
    plan3.destination = 2;
    plan3.weights = eventWeights;

    routePlans.push_back(plan1);
    routePlans.push_back(plan2);
    routePlans.push_back(plan3);

    // Calculate initial routes
    for (RoutePlan& plan : routePlans)
    {
        plan.result = RoutePlanner::findOptimalRoute(
            eventGalaxy,
            plan.source,
            plan.destination,
            plan.weights
        );
    }

    if (routePlans[0].result.found &&
        routePlans[0].result.routeIds.size() == 1)
    {
        DynamicEvent blockedEvent;

        blockedEvent.id = 1;
        blockedEvent.type = EventType::RouteBlocked;
        blockedEvent.eventTime = 5;
        blockedEvent.severity = 1.0;

        blockedEvent.sourcePlanet = 0;
        blockedEvent.destinationPlanet = 2;

        blockedEvent.routeId =
            routePlans[0].result.routeIds[0];

        blockedEvent.description =
            "Direct route Earth to Jupiter is blocked";

        // Create an independent copy for indexed replanning
        vector<RoutePlan> indexedPlans = routePlans;

        // Initialize the reverse route index
        IncrementalReplanner indexedReplanner;
        indexedReplanner.buildIndex(indexedPlans);

        // Preserve the original galaxy and plans for benchmarking
        Galaxy benchmarkGalaxy = eventGalaxy;
        vector<RoutePlan> benchmarkPlans = routePlans;

        EventManager eventManager;

        if (eventManager.applyEvent(eventGalaxy, blockedEvent))
        {
            ReplanningStatistics stats =
                IncrementalReplanner::replanAffectedRoutes(
                    eventGalaxy,
                    routePlans,
                    blockedEvent
                );

            // Execute optimized indexed replanning
            ReplanningStatistics indexedStats =
                indexedReplanner.replanIndexedRoutes(
                    eventGalaxy,
                    indexedPlans,
                    blockedEvent
                );

            // Verify that both algorithms produce equal results
            bool sameResults = true;

            for (size_t i = 0; i < routePlans.size(); i++)
            {
                const PathResult& original = routePlans[i].result;
                const PathResult& optimized = indexedPlans[i].result;

                if (original.found != optimized.found ||
                    original.path != optimized.path ||
                    original.routeIds != optimized.routeIds ||
                    original.totalCost != optimized.totalCost)
                {
                    sameResults = false;
                    break;
                }
            }

            cout << "\n===== INDEXED REPLANNING =====\n";

            cout << "Total plans: "
                << indexedStats.totalPlans << endl;

            cout << "Affected plans: "
                << indexedStats.affectedPlans << endl;

            cout << "Unchanged plans: "
                << indexedStats.unchangedPlans << endl;

            cout << "Replanned routes: "
                << indexedStats.replannedRoutes << endl;

            cout << "Failed routes: "
                << indexedStats.failedRoutes << endl;

            cout << "\n===== PERFORMANCE COMPARISON =====\n";

            cout << "Selective replanning: "
                << stats.executionTime << " ms" << endl;

            cout << "Indexed replanning: "
                << indexedStats.executionTime << " ms" << endl;

            // Test a second event using the updated reverse index
            Galaxy secondGalaxy = eventGalaxy;

            vector<RoutePlan> secondPlans = indexedPlans;

            IncrementalReplanner secondReplanner =
                indexedReplanner;

            DynamicEvent secondEvent = blockedEvent;

            secondEvent.id = 2;
            secondEvent.eventTime = 10;
            secondEvent.sourcePlanet = 1;
            secondEvent.destinationPlanet = 2;

            secondEvent.description =
                "Route from Mars to Jupiter is blocked";

            if (secondPlans[2].result.found &&
                !secondPlans[2].result.routeIds.empty())
            {
                secondEvent.routeId =
                    secondPlans[2].result.routeIds[0];

                if (eventManager.applyEvent(
                    secondGalaxy, secondEvent))
                {
                    ReplanningStatistics secondStats =
                        secondReplanner.replanIndexedRoutes(
                            secondGalaxy,
                            secondPlans,
                            secondEvent
                        );

                    cout << "\n===== SECOND EVENT TEST =====\n";

                    cout << "Total plans: "
                        << secondStats.totalPlans << endl;

                    cout << "Affected plans: "
                        << secondStats.affectedPlans << endl;

                    cout << "Unchanged plans: "
                        << secondStats.unchangedPlans << endl;

                    cout << "Replanned routes: "
                        << secondStats.replannedRoutes << endl;

                    cout << "Failed routes: "
                        << secondStats.failedRoutes << endl;

                    cout << "Execution time: "
                        << secondStats.executionTime
                        << " ms" << endl;
                }
            }

            cout << "Results match: "
                << (sameResults ? "YES" : "NO") << endl;

            BenchmarkResult benchmarkResult =
                PerformanceBenchmark::runBenchmark(
                    benchmarkGalaxy,
                    benchmarkPlans,
                    blockedEvent
                );

            PerformanceBenchmark::displayResults(benchmarkResult);

            if (indexedStats.executionTime > 0)
            {
                cout << "Speedup: "
                    << stats.executionTime /
                    indexedStats.executionTime
                    << "x" << endl;
            }

            cout << "\nTotal plans: "
                << stats.totalPlans << endl;

            cout << "Affected plans: "
                << stats.affectedPlans << endl;

            cout << "Unchanged plans: "
                << stats.unchangedPlans << endl;

            cout << "Replanned routes: "
                << stats.replannedRoutes << endl;

            cout << "Failed routes: "
                << stats.failedRoutes << endl;

            cout << "Execution time: "
                << stats.executionTime << " ms" << endl;

            for (const RoutePlan& plan : routePlans)
            {
                cout << "\nPlan " << plan.id << ": ";

                if (!plan.result.found)
                {
                    cout << "No available route" << endl;
                    continue;
                }

                for (int planetId : plan.result.path)
                {
                    cout << eventGalaxy.getPlanets()[planetId].name
                        << " ";
                }

                cout << "\nDistance: "
                    << plan.result.totalDistance << endl;
            }
        }
    }
    else
    {
        cout << "Test requires an available direct route "
            << "from Earth to Jupiter." << endl;
    }

    // Test synthetic dataset generation
    {
        cout << "\n===== SMALL DATASET TEST =====\n";

        DatasetConfig config =
            DatasetGenerator::getConfiguration(
                DatasetSize::Small
            );

        // Measure the execution time of galaxy generation
        auto galaxyStart = chrono::steady_clock::now();

        Galaxy generatedGalaxy =
            DatasetGenerator::generateGalaxy(config);

        auto galaxyEnd = chrono::steady_clock::now();

        double galaxyGenerationTime =
            chrono::duration<double, milli>(
                galaxyEnd - galaxyStart
            ).count();

        cout << "Galaxy generation time: "
            << galaxyGenerationTime << " ms" << endl;

        cout << "Generated planets: "
            << generatedGalaxy.getPlanetCount() << endl;

        cout << "Generated routes: "
            << generatedGalaxy.getRouteCount() << endl;

        // Measure the execution time of initial route planning
        auto planningStart = chrono::steady_clock::now();

        cout << "\nGenerating initial route plans..."
            << endl;

        vector<RoutePlan> generatedPlans =
            DatasetGenerator::generateRoutePlans(
                generatedGalaxy,
                config
            );

        auto planningEnd = chrono::steady_clock::now();

        double planningTime =
            chrono::duration<double, milli>(
                planningEnd - planningStart
            ).count();

        cout << "Initial route planning time: "
            << planningTime << " ms" << endl;

        cout << "Total generation and planning time: "
            << galaxyGenerationTime + planningTime
            << " ms" << endl;

        cout << "Generated plans: "
            << generatedPlans.size() << endl;

        int successfulPlans = 0;

        for (const RoutePlan& plan : generatedPlans)
        {
            if (plan.result.found)
            {
                successfulPlans++;
            }
        }

        cout << "Successful plans: "
            << successfulPlans << endl;

        cout << "Failed plans: "
            << generatedPlans.size() - successfulPlans
            << endl;

        bool validDataset =
            generatedGalaxy.getPlanetCount() ==
            config.planetCount &&
            generatedGalaxy.getRouteCount() ==
            config.routeCount &&
            generatedPlans.size() ==
            config.planCount &&
            successfulPlans == config.planCount;

        cout << "Dataset validation: "
            << (validDataset ? "PASSED" : "FAILED")
            << endl;

        // Compare standard and bidirectional Dijkstra
        if (validDataset)
        {
            cout << "\n===== ADVANCED ROUTE PLANNER TEST =====\n";

            AdvancedRoutePlanner advancedPlanner;

            // Measure reverse graph construction
            auto indexStart = std::chrono::steady_clock::now();

            advancedPlanner.buildReverseGraph(generatedGalaxy);

            auto indexEnd = std::chrono::steady_clock::now();

            double indexTime =
                std::chrono::duration<double, std::milli>(
                    indexEnd - indexStart
                ).count();

            int testedPlans = 0;
            int matchingResults = 0;

            long long standardNodes = 0;
            long long bidirectionalNodes = 0;

            double standardTime = 0;
            double bidirectionalTime = 0;

            // Test the first 100 route plans
            for (const RoutePlan& plan : generatedPlans)
            {
                if (testedPlans >= 100)
                    break;

                // Standard Dijkstra
                auto start = std::chrono::steady_clock::now();

                PathResult standardResult =
                    RoutePlanner::findOptimalRoute(
                        generatedGalaxy,
                        plan.source,
                        plan.destination,
                        plan.weights
                    );

                auto end = std::chrono::steady_clock::now();

                standardTime +=
                    std::chrono::duration<double, std::milli>(
                        end - start
                    ).count();

                // Bidirectional Dijkstra
                start = std::chrono::steady_clock::now();

                PathResult advancedResult =
                    advancedPlanner.findBidirectionalRoute(
                        generatedGalaxy,
                        plan.source,
                        plan.destination,
                        plan.weights
                    );

                end = std::chrono::steady_clock::now();

                bidirectionalTime +=
                    std::chrono::duration<double, std::milli>(
                        end - start
                    ).count();

                standardNodes += standardResult.exploredNodes;
                bidirectionalNodes += advancedResult.exploredNodes;

                // Verify equivalent optimal costs
                bool match =
                    standardResult.found == advancedResult.found;

                if (match && standardResult.found)
                {
                    double tolerance =
                        1e-9 * (1.0 + std::fabs(
                            standardResult.totalCost
                        ));

                    match =
                        std::isfinite(standardResult.totalCost) &&
                        std::isfinite(advancedResult.totalCost) &&
                        std::fabs(
                            standardResult.totalCost -
                            advancedResult.totalCost
                        ) <= tolerance;
                }

                if (match)
                    matchingResults++;

                testedPlans++;
            }

            cout << "Tested plans: "
                << testedPlans << endl;

            cout << "Matching results: "
                << matchingResults << endl;

            cout << "Mismatched results: "
                << testedPlans - matchingResults << endl;

            cout << "\nStandard Dijkstra time: "
                << standardTime << " ms" << endl;

            cout << "Bidirectional Dijkstra time: "
                << bidirectionalTime << " ms" << endl;

            cout << "Reverse graph construction: "
                << indexTime << " ms" << endl;

            cout << "\nStandard explored nodes: "
                << standardNodes << endl;

            cout << "Bidirectional explored nodes: "
                << bidirectionalNodes << endl;

            if (bidirectionalTime > 0)
            {
                cout << "Search speedup: "
                    << standardTime / bidirectionalTime
                    << "x" << endl;
            }

            if (standardNodes > 0)
            {
                benchmarkReduction = 100.0 * (1.0 - static_cast<double>(bidirectionalNodes) / standardNodes);
                benchmarkReductionAvailable = true;
                benchmarkQueries = testedPlans;
                cout << "Node exploration reduction: "
                    << 100.0 *
                    (1.0 - static_cast<double>(
                        bidirectionalNodes
                        ) / standardNodes)
                    << "%" << endl;
            }

            cout << "Correctness validation: "
                << (testedPlans > 0 &&
                    matchingResults == testedPlans
                    ? "PASSED" : "FAILED")
                << endl;
        }

        // Benchmark a dynamic event on the generated galaxy
        if (validDataset)
        {
            const RoutePlan& selectedPlan =
                generatedPlans.front();

            if (!selectedPlan.result.routeIds.empty())
            {
                int blockedRouteId =
                    selectedPlan.result.routeIds.front();

                DynamicEvent testEvent;

                testEvent.id = 100;
                testEvent.eventTime = 10;

                testEvent.type = EventType::RouteBlocked;
                testEvent.routeId = blockedRouteId;

                testEvent.description =
                    "Synthetic dataset route blockage";

                // Identify the endpoints of the blocked route
                for (const auto& routes :
                    generatedGalaxy.getAdjacencyList())
                {
                    for (const Route& route : routes)
                    {
                        if (route.id == blockedRouteId)
                        {
                            testEvent.sourcePlanet = route.from;
                            testEvent.destinationPlanet = route.to;
                            break;
                        }
                    }
                }

                cout << "\n===== DATASET REPLANNING BENCHMARK =====\n";

                cout << "Blocked route ID: "
                    << blockedRouteId << endl;

                BenchmarkResult smallBenchmark =
                    PerformanceBenchmark::runBenchmark(
                        generatedGalaxy,
                        generatedPlans,
                        testEvent
                    );

                PerformanceBenchmark::displayResults(
                    smallBenchmark
                );
            }
        }
    }

    // Execute route planner correctness tests
    RoutePlannerTests::runAllTests();

    cout << "\n===== MEMORY BUDGET TEST =====\n";
    ComputationalBudget memoryTestBudget;
    memoryTestBudget.maxMemoryBytes = 1;
    MetaOptimizer memoryTestOptimizer(memoryTestBudget);
    auto memoryTestRoute = RoutePlanner::findOptimalRoute(
        galaxy, 0, 2, distanceWeights, &memoryTestOptimizer);
    cout << "Restricted memory test: "
        << (MetaOptimizer::getPeakMemoryBytes() > 1 &&
            memoryTestRoute.budgetExceeded && !memoryTestRoute.found &&
            memoryTestOptimizer.getStatistics().exploredNodes == 0
            ? "PASSED" : "FAILED") << endl;
    cout << "Final peak process memory (MiB): "
        << MetaOptimizer::getPeakMemoryBytes() / (1024.0 * 1024.0) << endl;
    // Report the pre-event civilization plan separately from independent tests.
    double plannedDistance = 0.0;
    double plannedRouteRisk = 0.0;
    auto accumulateTravel = [&](const ScheduleResult& plan) {
        for (const auto& assignment : plan.assignments) {
            plannedDistance += assignment.route.totalDistance;
            plannedRouteRisk += assignment.route.totalRisk;
        }
    };
    accumulateTravel(schedule);
    accumulateTravel(proactiveResult.schedule);
    const double programTimeMs = std::chrono::duration<double, std::milli>(
        std::chrono::steady_clock::now() - programStart).count();
    // Verify that stations and colonies can participate in the same graph.
    Galaxy locationTest;
    Planet station; station.id = 0; station.name = "Station";
    station.locationType = LocationType::SpaceStation;
    Planet colony; colony.id = 1; colony.name = "Colony";
    colony.locationType = LocationType::Colony;
    locationTest.addPlanet(station); locationTest.addPlanet(colony);
    Route connection; connection.id = 0; connection.from = 0; connection.to = 1;
    connection.distance = 1; connection.reliability = 1; connection.available = true;
    locationTest.addRoute(connection);
    const auto locationPath = RoutePlanner::findOptimalRoute(locationTest, 0, 1, distanceWeights);
    cout << "\nMixed location routing test: " << (locationPath.found &&
        locationTest.getPlanets()[0].locationType == LocationType::SpaceStation &&
        locationTest.getPlanets()[1].locationType == LocationType::Colony ? "PASSED" : "FAILED") << endl;
    cout << "\n===== FINAL PERFORMANCE SUMMARY =====\n";
    cout << "Scope: pre-event demo plan; benchmark and event test reported separately\n";
    cout << "Civilization score: " << civilizationResult.finalScore << endl;
    cout << "Estimated population survival (%): " << 100.0 * civilizationMetrics.populationSurvival << endl;
    cout << "Scheduled resource cargo (not delivered): " << totalReservedResources + proactiveResult.totalScheduledSupply << endl;
    cout << "Remaining forecast shortage: " << proactiveResult.remainingShortage << endl;
    cout << "Projected resource waste: " << projectedWaste << endl;
    cout << "Scheduled missions: " << totalScheduledMissions << endl;
    cout << "Unscheduled missions: " << totalUnscheduledMissions << endl;
    cout << "Completed/failed missions and actual deliveries: not simulated\n";
    cout << "Planned distance: " << plannedDistance << endl;
    cout << "Planned fuel: " << totalConsumedFuel << endl;
    cout << "Planned transportation cost: " << civilizationTransportCost << endl;
    cout << "Sum of planned route risk values: " << plannedRouteRisk << endl;
    cout << "Estimated mean mission failure risk (%): " << 100.0 * civilizationMetrics.risk << endl;
    cout << "Shared-budget graph nodes explored: " << systemStats.exploredNodes << endl;
    cout << "Shared-budget search requests: " << systemStats.processedRequests << endl;
    cout << "Regular scheduling spacecraft candidates inspected: "
        << schedule.spacecraftCandidatesEvaluated << endl;
    cout << "Proactive scheduling spacecraft candidates inspected: "
        << proactiveResult.schedule.spacecraftCandidatesEvaluated << endl;
    cout << "Other candidate/state counts: not instrumented\n";
    if (benchmarkReductionAvailable)
        cout << "Benchmark node reduction (%), " << benchmarkQueries << " queries: " << benchmarkReduction << endl;
    else
        cout << "Benchmark node reduction: unavailable\n";
    cout << "Shared route event test: affected plans: " << sharedReplanning.affectedPlans << endl;
    cout << "Shared route event test: pending plans: " << sharedReplanning.pendingPlans << endl;
    if (sharedReplanning.affectedPlans > 0)
        cout << "Single-event replanning time (ms): " << sharedReplanning.executionTime << endl;
    else
        cout << "Single-event replanning time: unavailable\n";
    cout << "Shared planning elapsed (ms): " << systemStats.executionTimeMs << endl;
    cout << "Program elapsed through tests (ms): " << programTimeMs << endl;
    cout << "Peak process memory (MiB): " << MetaOptimizer::getPeakMemoryBytes() / (1024.0 * 1024.0) << endl;
    return 0;
}