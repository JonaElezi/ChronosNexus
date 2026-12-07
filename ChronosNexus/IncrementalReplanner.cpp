#include "IncrementalReplanner.h"
#include <algorithm>
#include <chrono>

using namespace std;

// Check whether an event affects an existing path
bool IncrementalReplanner::isPathAffected(
    const PathResult& path,
    const DynamicEvent& event)
{
    if (!path.found)
        return false;

    switch (event.type)
    {
    case EventType::RouteBlocked:
    case EventType::WormholeCollapse:
    case EventType::PirateAttack:
    case EventType::RouteRiskIncrease:

        return find(
            path.routeIds.begin(),
            path.routeIds.end(),
            event.routeId
        ) != path.routeIds.end();

    default:
        return false;
    }
}

// Recalculate only affected route plans
ReplanningStatistics
IncrementalReplanner::replanAffectedRoutes(
    const Galaxy& galaxy,
    vector<RoutePlan>& plans,
    const DynamicEvent& event)
{
    auto start = chrono::steady_clock::now();

    ReplanningStatistics stats;

    stats.totalPlans = static_cast<int>(plans.size());

    for (RoutePlan& plan : plans)
    {
        if (!isPathAffected(plan.result, event))
        {
            stats.unchangedPlans++;
            continue;
        }

        stats.affectedPlans++;

        plan.result = RoutePlanner::findOptimalRoute(
            galaxy,
            plan.source,
            plan.destination,
            plan.weights
        );

        if (plan.result.found)
        {
            stats.replannedRoutes++;
        }
        else
        {
            stats.failedRoutes++;
        }
    }

    auto end = chrono::steady_clock::now();

    stats.executionTime =
        chrono::duration<double, milli>(
            end - start).count();

    return stats;
}

// Register all routes used by a plan
void IncrementalReplanner::indexPlan(
    size_t planIndex,
    const PathResult& result)
{
    if (!result.found)
        return;

    for (int routeId : result.routeIds)
    {
        routeIndex[routeId].insert(planIndex);
    }
}

// Remove outdated references from the index
void IncrementalReplanner::removePlan(
    size_t planIndex,
    const PathResult& result)
{
    for (int routeId : result.routeIds)
    {
        auto it = routeIndex.find(routeId);

        if (it == routeIndex.end())
            continue;

        it->second.erase(planIndex);

        if (it->second.empty())
        {
            routeIndex.erase(it);
        }
    }
}

// Build the initial reverse route index
void IncrementalReplanner::buildIndex(
    const vector<RoutePlan>& plans)
{
    routeIndex.clear();

    for (size_t i = 0; i < plans.size(); i++)
    {
        indexPlan(i, plans[i].result);
    }
}

// Optimized incremental replanning
ReplanningStatistics
IncrementalReplanner::replanIndexedRoutes(
    const Galaxy& galaxy,
    vector<RoutePlan>& plans,
    const DynamicEvent& event,
    const AdvancedRoutePlanner* advancedPlanner)
{
    auto start = chrono::steady_clock::now();

    ReplanningStatistics stats;

    stats.totalPlans =
        static_cast<int>(plans.size());

    // Handle route-blocking events
    if (event.type == EventType::RouteBlocked ||
        event.type == EventType::WormholeCollapse ||
        event.type == EventType::PirateAttack ||
        event.type == EventType::RouteRiskIncrease)
    {
        auto it = routeIndex.find(event.routeId);

        if (it != routeIndex.end())
        {
            // Copy affected indices before modifying the index
            vector<size_t> affectedIndices(
                it->second.begin(),
                it->second.end()
            );

            for (size_t index : affectedIndices)
            {
                RoutePlan& plan = plans[index];

                stats.affectedPlans++;

                // Remove the previous path from the index
                removePlan(index, plan.result);
                // Use adaptive optimization when available
                if (advancedPlanner != nullptr)
                {
                    plan.result =
                        advancedPlanner->findAdaptiveRoute(
                            galaxy,
                            plan.source,
                            plan.destination,
                            plan.weights
                        );
                }
                else
                {
                    // Preserve standard Dijkstra for comparison
                    plan.result =
                        RoutePlanner::findOptimalRoute(
                            galaxy,
                            plan.source,
                            plan.destination,
                            plan.weights
                        );
                }

                if (plan.result.found)
                {
                    stats.replannedRoutes++;

                    // Register the new path
                    indexPlan(index, plan.result);
                }
                else
                {
                    stats.failedRoutes++;
                }
            }
        }
    }

    stats.unchangedPlans =
        stats.totalPlans - stats.affectedPlans;

    auto end = chrono::steady_clock::now();

    stats.executionTime =
        chrono::duration<double, milli>(
            end - start).count();

    return stats;
}