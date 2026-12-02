#pragma once

#include <vector>
#include "Planet.h"
#include "Route.h"

class Galaxy
{
private:
    std::vector<Planet> planets;
    std::vector<std::vector<Route>> adjacencyList;

public:
    void addPlanet(const Planet& planet);

    void addRoute(const Route& route);

    void displayGalaxy() const;

    int getPlanetCount() const;

    int getRouteCount() const;
};
