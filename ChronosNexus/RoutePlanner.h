#pragma once

#include <vector>
#include <limits>
#include "Galaxy.h"
#include "MetaOptimizer.h"

struct RouteWeights
{
    double distance = 1.0;
    double fuel = 1.0;
    double time = 1.0;
    double risk = 1.0;
    double reliability = 1.0;
};

struct PathResult
{
    bool found = false;
    bool budgetExceeded = false;

    std::vector<int> path;
    std::vector<int> routeIds;

    double totalCost =
        std::numeric_limits<double>::infinity();

    double totalDistance = 0;
    double totalFuel = 0;
    double totalTime = 0;
    double totalRisk = 0;
    double totalReliability = 1.0;

    int exploredNodes = 0;
};

class RoutePlanner
{
public:
    static PathResult findOptimalRoute(
        const Galaxy& galaxy,
        int source,
        int destination,
        const RouteWeights& weights,
        MetaOptimizer* optimizer = nullptr
    );
};