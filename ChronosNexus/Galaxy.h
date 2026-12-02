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
    bool setRouteAvailability(int routeId, bool available);

    void displayGalaxy() const;

    int getPlanetCount() const;

    int getRouteCount() const;

    const std::vector<Planet>& getPlanets() const;

    const std::vector<std::vector<Route>>&
        getAdjacencyList() const;

};
