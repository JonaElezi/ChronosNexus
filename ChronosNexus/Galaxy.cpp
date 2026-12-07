#include "Galaxy.h"
#include <iostream>
#include <stdexcept>
#include <cmath>
#include <algorithm>
#include <cmath>
#include <limits>

using namespace std;

void Galaxy::addPlanet(const Planet& planet)
{
    if (planet.id != planets.size())
    {
        throw invalid_argument("Invalid planet ID");
    }

    planets.push_back(planet);
    adjacencyList.emplace_back();
}

void Galaxy::addRoute(const Route& route)
{
    if (route.from >= 0 && route.from < planets.size() &&
        route.to >= 0 && route.to < planets.size())
    {
        adjacencyList[route.from].push_back(route);
    }
    else
    {
        throw invalid_argument("Invalid route endpoints");
    }
}

int Galaxy::getPlanetCount() const
{
    return static_cast<int>(planets.size());
}

int Galaxy::getRouteCount() const
{
    int count = 0;

    for (const auto& routes : adjacencyList)
    {
        count += static_cast<int>(routes.size());
    }

    return count;
}

void Galaxy::displayGalaxy() const
{
    cout << "\n===== GALAXY INFORMATION =====\n";

    cout << "Total planets: " << getPlanetCount() << endl;
    cout << "Total routes: " << getRouteCount() << endl;

    for (const Planet& planet : planets)
    {
        const char* type = planet.locationType == LocationType::Colony ? "Colony" :
            planet.locationType == LocationType::SpaceStation ? "Space station" : "Planet";
        cout << "\n" << type << ": " << planet.name << endl;
        cout << "Population: " << planet.population << endl;

        cout << "Connected routes:" << endl;

        for (const Route& route : adjacencyList[planet.id])
        {
            cout << "  -> " << planets[route.to].name
                << " | Distance: " << route.distance
                << " | Fuel: " << route.fuelCost
                << " | Risk: " << route.risk
                << " | Available: "
                << (route.available ? "Yes" : "No")
                << endl;
        }
    }
}

const std::vector<Planet>& Galaxy::getPlanets() const
{
    return planets;
}

const std::vector<std::vector<Route>>&
Galaxy::getAdjacencyList() const
{
    return adjacencyList;
}

bool Galaxy::setRouteAvailability(int routeId, bool available)
{
    for (auto& routes : adjacencyList)
    {
        for (auto& route : routes)
        {
            if (route.id == routeId)
            {
                route.available = available;
                return true;
            }
        }
    }

    return false;
}

// Reserve resources without violating minimum reserves
bool Galaxy::reserveResource(
    int planetId,
    ResourceType type,
    double amount)
{
    // Validate input parameters
    if (planetId < 0 ||
        planetId >= getPlanetCount() ||
        !std::isfinite(amount) ||
        amount <= 0)
    {
        return false;
    }

    Planet& planet = planets[planetId];

    // Find the requested resource
    for (Resource& resource : planet.resources)
    {
        if (resource.type != type)
            continue;

        // Protect the minimum required reserve
        double available =
            resource.quantity -
            resource.minimumRequired;

        if (available < amount)
            return false;

        // Deduct the reserved quantity
        resource.quantity -= amount;

        return true;
    }

    // Requested resource does not exist
    return false;
}
// Increase route risk while keeping it within [0, 1]
bool Galaxy::increaseRouteRisk(
    int routeId, double amount)
{
    if (!std::isfinite(amount) || amount < 0)
        return false;

    for (auto& routes : adjacencyList)
    {
        for (auto& route : routes)
        {
            if (route.id == routeId)
            {
                route.risk =
                    std::min(1.0, route.risk + amount);

                return true;
            }
        }
    }

    return false;
}

// Reduce resource production by a given fraction
bool Galaxy::decreaseResourceProduction(
    int planetId,
    ResourceType type,
    double fraction)
{
    if (planetId < 0 ||
        planetId >= getPlanetCount() ||
        !std::isfinite(fraction) ||
        fraction < 0 || fraction > 1)
    {
        return false;
    }

    for (auto& resource : planets[planetId].resources)
    {
        if (resource.type == type)
        {
            resource.productionRate *=
                (1.0 - fraction);

            return true;
        }
    }

    return false;
}

// Increase population and proportional consumption
bool Galaxy::increasePopulation(
    int planetId, double fraction)
{
    if (planetId < 0 ||
        planetId >= getPlanetCount() ||
        !std::isfinite(fraction) ||
        fraction < 0)
    {
        return false;
    }

    Planet& planet = planets[planetId];

    using PopulationType = decltype(planet.population);

    long double newPopulation =
        static_cast<long double>(planet.population) *
        (1.0L + fraction);

    if (!std::isfinite(newPopulation) ||
        newPopulation >
        std::numeric_limits<PopulationType>::max())
    {
        return false;
    }

    for (const auto& resource : planet.resources)
    {
        if (!std::isfinite(
            resource.consumptionRate * (1.0 + fraction)))
        {
            return false;
        }
    }

    planet.population =
        static_cast<PopulationType>(newPopulation);

    for (auto& resource : planet.resources)
    {
        resource.consumptionRate *=
            (1.0 + fraction);
    }

    return true;
}

// Remove available stock and stop local production
bool Galaxy::setResourceUnavailable(
    int planetId, ResourceType type)
{
    if (planetId < 0 ||
        planetId >= getPlanetCount())
    {
        return false;
    }

    for (auto& resource : planets[planetId].resources)
    {
        if (resource.type == type)
        {
            resource.quantity = 0;
            resource.productionRate = 0;

            return true;
        }
    }

    return false;
}