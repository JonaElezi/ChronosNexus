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
    const RouteWeights& weights)
{
    PathResult result;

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

    dist[source] = 0;
    pq.push({ 0, source });

    while (!pq.empty())
    {
        double currentCost = pq.top().first;
        int u = pq.top().second;

        pq.pop();

        if (currentCost > dist[u])
            continue;

        result.exploredNodes++;

        if (u == destination)
            break;

        for (const Route& route : graph[u])
        {
            if (!route.available ||
                route.reliability <= 0)
                continue;

            int v = route.to;

            double cost =
                weights.distance * route.distance +
                weights.fuel * route.fuelCost +
                weights.time * route.travelTime +
                weights.risk * route.risk +
                weights.reliability *
                (-log(route.reliability));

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