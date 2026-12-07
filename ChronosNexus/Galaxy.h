#pragma once

#include <vector>
#include "Planet.h"
#include "Route.h"
#include "Resource.h"

class Galaxy
{
private:
    std::vector<Planet> planets;
    std::vector<std::vector<Route>> adjacencyList;

public:
    void addPlanet(const Planet& planet);

    void addRoute(const Route& route);
    bool setRouteAvailability(int routeId, bool available);

    // Dynamic route and resource updates
    bool increaseRouteRisk(int routeId, double amount);

    bool decreaseResourceProduction(
        int planetId,
        ResourceType type,
        double fraction
    );

    bool increasePopulation(
        int planetId,
        double fraction
    );

    bool setResourceUnavailable(
        int planetId,
        ResourceType type
    );

    bool reserveResource(
        int planetId,
        ResourceType type,
        double amount
    );

    void displayGalaxy() const;

    int getPlanetCount() const;

    int getRouteCount() const;

    const std::vector<Planet>& getPlanets() const;

    const std::vector<std::vector<Route>>&
        getAdjacencyList() const;

};
