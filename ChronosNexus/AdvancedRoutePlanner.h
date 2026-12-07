#pragma once

#include <vector>
#include <utility>
#include "Galaxy.h"
#include "RoutePlanner.h"

// Advanced multi-objective route optimization
class AdvancedRoutePlanner
{
private:

    // Incoming routes represented by source and edge index
    std::vector<
        std::vector<std::pair<int, std::size_t>>
    > reverseGraph;

    // Galaxy associated with the reverse index
    const Galaxy* indexedGalaxy = nullptr;

    // Validate optimization weights
    static bool validateWeights(
        const RouteWeights& weights
    );

    // Calculate multi-objective edge cost
    static double calculateRouteCost(
        const Route& route,
        const RouteWeights& weights
    );

public:

    // Build reverse adjacency index
    void buildReverseGraph(
        const Galaxy& galaxy
    );

    // Bidirectional Dijkstra with optional computational budget
    PathResult findBidirectionalRoute(
        const Galaxy& galaxy,
        int source,
        int destination,
        const RouteWeights& weights,
        MetaOptimizer* optimizer = nullptr
    ) const;

    // Adaptive route optimization with budget management
    PathResult findAdaptiveRoute(
        const Galaxy& galaxy,
        int source,
        int destination,
        const RouteWeights& weights,
        MetaOptimizer* optimizer = nullptr
    ) const;
};
