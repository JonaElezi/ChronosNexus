#include <iostream>
#include "Galaxy.h"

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

    // Display galaxy
    galaxy.displayGalaxy();

    return 0;
}