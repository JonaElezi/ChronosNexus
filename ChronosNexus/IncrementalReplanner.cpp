#include "IncrementalReplanner.h"
#include <algorithm>
#include <chrono>
#include <utility>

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
    const DynamicEvent& event,
    MetaOptimizer* optimizer)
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

        // Preserve affected plans when the budget is exhausted
        if (optimizer && !optimizer->isBudgetAvailable())
        {
            optimizer->markBudgetExceeded();

            stats.budgetExceeded = true;
            stats.pendingPlans++;

            continue;
        }

        // Calculate the new path before replacing the old one
        PathResult newResult =
            RoutePlanner::findOptimalRoute(
                galaxy,
                plan.source,
                plan.destination,
                plan.weights,
                optimizer
            );

        // Interrupted searches are not failed routes
        if (newResult.budgetExceeded)
        {
            stats.budgetExceeded = true;
            stats.pendingPlans++;

            continue;
        }

        plan.result = move(newResult);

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

// Optimized incremental replanning with budget control
ReplanningStatistics
IncrementalReplanner::replanIndexedRoutes(
    const Galaxy& galaxy,
    vector<RoutePlan>& plans,
    const DynamicEvent& event,
    const AdvancedRoutePlanner* advancedPlanner,
    MetaOptimizer* optimizer)
{
    auto start = chrono::steady_clock::now();

    ReplanningStatistics stats;

    stats.totalPlans =
        static_cast<int>(plans.size());

    // Handle events affecting existing routes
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

            stats.affectedPlans =
                static_cast<int>(affectedIndices.size());

            // Use deterministic processing order
            sort(
                affectedIndices.begin(),
                affectedIndices.end()
            );

            for (size_t i = 0;
                i < affectedIndices.size(); i++)
            {
                // Stop when the shared budget is exhausted
                if (optimizer &&
                    !optimizer->isBudgetAvailable())
                {
                    optimizer->markBudgetExceeded();

                    stats.budgetExceeded = true;

                    stats.pendingPlans =
                        static_cast<int>(
                            affectedIndices.size() - i
                            );

                    break;
                }

                size_t index = affectedIndices[i];

                RoutePlan& plan = plans[index];

                PathResult newResult;

                // Use adaptive optimization when available
                if (advancedPlanner != nullptr)
                {
                    newResult =
                        advancedPlanner->findAdaptiveRoute(
                            galaxy,
                            plan.source,
                            plan.destination,
                            plan.weights,
                            optimizer
                        );
                }
                else
                {
                    // Preserve standard Dijkstra for comparison
                    newResult =
                        RoutePlanner::findOptimalRoute(
                            galaxy,
                            plan.source,
                            plan.destination,
                            plan.weights,
                            optimizer
                        );
                }

                // Preserve the old path and index if interrupted
                if (newResult.budgetExceeded)
                {
                    stats.budgetExceeded = true;

                    stats.pendingPlans =
                        static_cast<int>(
                            affectedIndices.size() - i
                            );

                    break;
                }

                // Update the index only after a completed search
                removePlan(index, plan.result);

                plan.result = move(newResult);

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