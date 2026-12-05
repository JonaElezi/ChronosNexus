#include <iostream>
#include "Galaxy.h"
#include "RoutePlanner.h"
#include "ResourceAllocator.h"
#include "MissionScheduler.h"
#include "ColonyOptimizer.h"

using namespace std;

int main()
{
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

    earth.resources.push_back(earthFood);

    // Mars food resources
    Resource marsFood;
    marsFood.type = ResourceType::Food;
    marsFood.quantity = 100;
    marsFood.minimumRequired = 500;
    marsFood.storageCapacity = 1000;
    marsFood.importance = 10;

    mars.resources.push_back(marsFood);

    // Jupiter food resources
    Resource jupiterFood;
    jupiterFood.type = ResourceType::Food;
    jupiterFood.quantity = 200;
    jupiterFood.minimumRequired = 400;
    jupiterFood.storageCapacity = 1000;
    jupiterFood.importance = 8;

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

    cout << "\n===== OPTIMAL ROUTE =====\n";

    RouteWeights weights;

    weights.distance = 1.0;
    weights.fuel = 1.0;
    weights.time = 1.0;
    weights.risk = 100.0;
    weights.reliability = 50.0;

    PathResult result = RoutePlanner::findOptimalRoute(
        galaxy, 0, 2, weights);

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
            distanceWeights);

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

    vector<Spacecraft> spacecrafts = { ship1, ship2 };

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
            distanceWeights);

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

    return 0;
}