#pragma once

#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <cstddef>
#include "Galaxy.h"
#include "RoutePlanner.h"
#include "DynamicEvent.h"
#include "AdvancedRoutePlanner.h"
#include "MetaOptimizer.h"

struct RoutePlan
{
    int id = 0;
    int source = -1;
    int destination = -1;

    RouteWeights weights;
    PathResult result;
};

struct ReplanningStatistics
{
    int totalPlans = 0;
    int affectedPlans = 0;
    int unchangedPlans = 0;
    int replannedRoutes = 0;
    int failedRoutes = 0;

    // Track interrupted replanning operations
    int pendingPlans = 0;
    bool budgetExceeded = false;

    double executionTime = 0;
};

class IncrementalReplanner
{
private:

    // Maps route IDs to the indices of plans using them
    std::unordered_map<
        int,
        std::unordered_set<std::size_t>
    > routeIndex;

    // Register a plan in the reverse index
    void indexPlan(
        std::size_t planIndex,
        const PathResult& result
    );

    // Remove outdated route references
    void removePlan(
        std::size_t planIndex,
        const PathResult& result
    );

public:

    // Build the reverse index from existing plans
    void buildIndex(
        const std::vector<RoutePlan>& plans
    );

    // Check whether an event affects a path
    static bool isPathAffected(
        const PathResult& path,
        const DynamicEvent& event
    );

    // Original algorithm for performance comparison
    static ReplanningStatistics replanAffectedRoutes(
        const Galaxy& galaxy,
        std::vector<RoutePlan>& plans,
        const DynamicEvent& event,
        MetaOptimizer* optimizer = nullptr
    );

    // Optimized indexed replanning algorithm
    ReplanningStatistics replanIndexedRoutes(
        const Galaxy& galaxy,
        std::vector<RoutePlan>& plans,
        const DynamicEvent& event,
        const AdvancedRoutePlanner* advancedPlanner = nullptr,
        MetaOptimizer* optimizer = nullptr
    );
};