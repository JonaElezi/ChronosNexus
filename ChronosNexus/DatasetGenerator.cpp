#include "DatasetGenerator.h"
#include "RoutePlanner.h"
#include "AdvancedRoutePlanner.h"

#include <random>
#include <string>
#include <unordered_set>
#include <stdexcept>
#include <cmath>
#include <cstdint>
#include <utility>

using namespace std;

// Return predefined dataset configurations
DatasetConfig DatasetGenerator::getConfiguration(
    DatasetSize size)
{
    DatasetConfig config;

    switch (size)
    {
    case DatasetSize::Small:
        config.planetCount = 100;
        config.routeCount = 500;
        config.planCount = 50;
        break;

    case DatasetSize::Medium:
        config.planetCount = 1000;
        config.routeCount = 10000;
        config.planCount = 500;
        break;

    case DatasetSize::Large:
        config.planetCount = 10000;
        config.routeCount = 100000;
        config.planCount = 5000;
        break;

    case DatasetSize::Extreme:
        config.planetCount = 100000;
        config.routeCount = 1000000;
        config.planCount = 50000;
        break;
    }

    return config;
}

// Generate a reproducible synthetic galaxy
Galaxy DatasetGenerator::generateGalaxy(
    const DatasetConfig& config)
{
    if (config.planetCount < 2)
    {
        throw invalid_argument(
            "At least two planets are required."
        );
    }

    long long maxRoutes =
        1LL * config.planetCount *
        (config.planetCount - 1);

    if (config.routeCount < config.planetCount ||
        config.routeCount > maxRoutes)
    {
        throw invalid_argument(
            "Invalid number of routes."
        );
    }

    Galaxy galaxy;

    mt19937 generator(config.seed);

    uniform_real_distribution<double>
        coordinateDist(0.0, 10000.0);

    uniform_real_distribution<double>
        levelDist(1.0, 100.0);

    uniform_int_distribution<long long>
        populationDist(10000, 1000000000);

    uniform_real_distribution<double>
        riskDist(0.01, 0.95);

    uniform_real_distribution<double>
        reliabilityDist(0.80, 1.0);

    uniform_real_distribution<double>
        capacityDist(100.0, 10000.0);

    uniform_int_distribution<int>
        planetDist(0, config.planetCount - 1);

    bernoulli_distribution wormholeDist(0.05);

    // Step 1: Generate planets
    for (int i = 0; i < config.planetCount; i++)
    {
        Planet planet;

        planet.id = i;
        planet.name = "Planet_" + to_string(i);

        planet.population =
            populationDist(generator);

        planet.x = coordinateDist(generator);
        planet.y = coordinateDist(generator);
        planet.z = coordinateDist(generator);

        planet.technologyLevel =
            levelDist(generator);

        planet.defenseLevel =
            levelDist(generator);

        planet.strategicImportance =
            levelDist(generator);

        galaxy.addPlanet(planet);
    }

    // Store unique directed connections
    unordered_set<uint64_t> usedConnections;

    usedConnections.reserve(config.routeCount);

    int routeId = 0;

    // Generate and insert a unique route
    auto createRoute = [&](int from, int to)
        {
            // Prevent self-loops
            if (from == to)
                return false;

            // Encode both endpoints into one unique key
            uint64_t key =
                static_cast<uint64_t>(from) *
                config.planetCount + to;

            // Prevent duplicate directed routes
            if (!usedConnections.insert(key).second)
                return false;

            const Planet& first =
                galaxy.getPlanets()[from];

            const Planet& second =
                galaxy.getPlanets()[to];

            double dx = first.x - second.x;
            double dy = first.y - second.y;
            double dz = first.z - second.z;

            Route route;

            route.id = routeId++;
            route.from = from;
            route.to = to;

            // Calculate three-dimensional distance
            route.distance =
                sqrt(dx * dx + dy * dy + dz * dz);

            route.travelTime = route.distance / 100.0;
            route.fuelCost = route.distance * 0.5;

            route.risk = riskDist(generator);

            route.capacity =
                capacityDist(generator);

            route.reliability =
                reliabilityDist(generator);

            route.available = true;

            route.isWormhole =
                wormholeDist(generator);

            // Wormholes reduce travel time and fuel usage
            if (route.isWormhole)
            {
                route.travelTime *= 0.1;
                route.fuelCost *= 0.3;
            }

            galaxy.addRoute(route);

            return true;
        };

    // Step 2: Create a directed ring.
    // Every planet is reachable from every other planet.
    for (int i = 0; i < config.planetCount; i++)
    {
        createRoute(
            i,
            (i + 1) % config.planetCount
        );
    }

    // Step 3: Add additional random connections
    while (routeId < config.routeCount)
    {
        int from = planetDist(generator);
        int to = planetDist(generator);

        createRoute(from, to);
    }

    return galaxy;
}

// Generate initial route plans for benchmarking
vector<RoutePlan> DatasetGenerator::generateRoutePlans(
    const Galaxy& galaxy,
    const DatasetConfig& config)
{
    if (galaxy.getPlanetCount() < 2 ||
        config.planCount < 0)
    {
        throw invalid_argument(
            "Invalid route plan configuration."
        );
    }

    vector<RoutePlan> plans;

    plans.reserve(config.planCount);

    // Initialize the optimized route planner
    AdvancedRoutePlanner advancedPlanner;

    // Build the reverse index once for all route searches
    if (galaxy.getPlanetCount() >= 500)
    {
        advancedPlanner.buildReverseGraph(galaxy);
    }

    // Separate random sequence for route plans
    mt19937 generator(config.seed + 1);

    uniform_int_distribution<int> planetDist(
        0,
        galaxy.getPlanetCount() - 1
    );

    uniform_real_distribution<double>
        weightDist(0.1, 3.0);

    for (int i = 0; i < config.planCount; i++)
    {
        RoutePlan plan;

        plan.id = i + 1;

        plan.source = planetDist(generator);

        do
        {
            plan.destination =
                planetDist(generator);

        } while (plan.source == plan.destination);

        // Generate different routing priorities
        plan.weights.distance =
            weightDist(generator);

        plan.weights.fuel =
            weightDist(generator);

        plan.weights.time =
            weightDist(generator);

        plan.weights.risk =
            weightDist(generator);

        plan.weights.reliability =
            weightDist(generator);

        // Calculate the initial route using adaptive optimization
        plan.result = advancedPlanner.findAdaptiveRoute(
            galaxy,
            plan.source,
            plan.destination,
            plan.weights
        );

        plans.push_back(std::move(plan));
    }

    return plans;
}