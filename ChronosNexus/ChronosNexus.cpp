#include <iostream>
#include "Galaxy.h"
#include "RoutePlanner.h"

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

    return 0;
}