#pragma once

#include <vector>
#include "Galaxy.h"
#include "RoutePlanner.h"
#include "MetaOptimizer.h"

struct ResourceTransfer
{
    int sourcePlanet = -1;
    int destinationPlanet = -1;

    ResourceType type = ResourceType::Food;

    double amount = 0;
    double transportCost = 0;

    PathResult route;
};

struct AllocationResult
{
    std::vector<ResourceTransfer> transfers;

    double totalTransferred = 0;
    double totalTransportCost = 0;
    double remainingDeficit = 0;
    // Indicates whether allocation was interrupted
    bool budgetExceeded = false;
};

class ResourceAllocator
{
public:
    static AllocationResult allocateResources(
        const Galaxy& galaxy,
        ResourceType type,
        const RouteWeights& weights,
        MetaOptimizer* optimizer = nullptr
    );
};
