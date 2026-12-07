#include "RoutePlanner.h"
#include <queue>
#include <algorithm>
#include <functional>
#include <cmath>
#include <utility>

using namespace std;

PathResult RoutePlanner::findOptimalRoute(
    const Galaxy& galaxy,
    int source,
    int destination,
    const RouteWeights& weights,
    MetaOptimizer* optimizer)
{
    PathResult result;

    // Stop before starting if the budget is exhausted
    if (optimizer && !optimizer->isBudgetAvailable())
    {
        optimizer->markBudgetExceeded();
        result.budgetExceeded = true;
        optimizer->recordSearch(0);
        return result;
    }

    int n = galaxy.getPlanetCount();

    const auto& graph = galaxy.getAdjacencyList();

    if (source < 0 || source >= n ||
        destination < 0 || destination >= n)
    {
        return result;
    }

    vector<double> dist(
        n, numeric_limits<double>::infinity());

    vector<int> parent(n, -1);
    vector<const Route*> parentRoute(n, nullptr);

    priority_queue<
        pair<double, int>,
        vector<pair<double, int>>,
        greater<pair<double, int>>
    > pq;

    // Validate optimization weights
    if (!std::isfinite(weights.distance) ||
        !std::isfinite(weights.fuel) ||
        !std::isfinite(weights.time) ||
        !std::isfinite(weights.risk) ||
        !std::isfinite(weights.reliability) ||
        weights.distance < 0 ||
        weights.fuel < 0 ||
        weights.time < 0 ||
        weights.risk < 0 ||
        weights.reliability < 0)
    {
        return result;
    }

    dist[source] = 0;
    pq.push({ 0, source });

    while (!pq.empty())
    {
        // Check the execution time limit
        if (optimizer && !optimizer->isTimeAvailable())
        {
            optimizer->markBudgetExceeded();
            result.budgetExceeded = true;
            optimizer->recordSearch(0);
            return result;
        }
        double currentCost = pq.top().first;
        int u = pq.top().second;

        pq.pop();

        if (currentCost > dist[u])
            continue;

        // Consume one node from the computational budget
        if (optimizer && !optimizer->tryExploreNode())
        {
            result.budgetExceeded = true;
            optimizer->recordSearch(0);
            return result;
        }

        result.exploredNodes++;

        if (u == destination)
            break;

        for (const Route& route : graph[u])
        {
            // Check the time budget while processing edges
            if (optimizer && !optimizer->isTimeAvailable())
            {
                optimizer->markBudgetExceeded();
                result.budgetExceeded = true;
                optimizer->recordSearch(0);
                return result;
            }

            // Skip unavailable or invalid routes
            if (!route.available ||
                !std::isfinite(route.reliability) ||
                route.reliability <= 0.0 ||
                route.reliability > 1.0)
            {
                continue;
            }

            int v = route.to;

            // Validate destination index
            if (v < 0 || v >= n)
            {
                continue;
            }

            double cost =
                weights.distance * route.distance +
                weights.fuel * route.fuelCost +
                weights.time * route.travelTime +
                weights.risk * route.risk +
                weights.reliability *
                (-log(route.reliability));

            // Dijkstra requires finite, non-negative costs
            if (!std::isfinite(cost) || cost < 0.0)
            {
                continue;
            }

            double newCost = dist[u] + cost;

            if (newCost < dist[v])
            {
                dist[v] = newCost;
                parent[v] = u;
                parentRoute[v] = &route;

                pq.push({ newCost, v });
            }
        }
    }

    // Record the completed search without counting nodes twice
    if (optimizer)
    {
        optimizer->recordSearch(0);
    }

    if (dist[destination] ==
        numeric_limits<double>::infinity())
    {
        return result;
    }

    result.found = true;
    result.totalCost = dist[destination];

    int current = destination;

    while (current != -1)
    {
        result.path.push_back(current);

        const Route* route = parentRoute[current];

        if (route != nullptr)
        {
            result.routeIds.push_back(route->id);

            result.totalDistance += route->distance;
            result.totalFuel += route->fuelCost;
            result.totalTime += route->travelTime;
            result.totalRisk += route->risk;
            result.totalReliability *= route->reliability;
        }

        current = parent[current];
    }

    reverse(result.path.begin(), result.path.end());

    reverse(result.routeIds.begin(),
        result.routeIds.end());

    return result;
}