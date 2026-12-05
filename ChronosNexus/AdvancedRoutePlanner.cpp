#include "AdvancedRoutePlanner.h"

#include <queue>
#include <algorithm>
#include <functional>
#include <cmath>
#include <limits>

using namespace std;

// Validate multi-objective optimization weights
bool AdvancedRoutePlanner::validateWeights(
    const RouteWeights& weights)
{
    return
        isfinite(weights.distance) &&
        isfinite(weights.fuel) &&
        isfinite(weights.time) &&
        isfinite(weights.risk) &&
        isfinite(weights.reliability) &&
        weights.distance >= 0 &&
        weights.fuel >= 0 &&
        weights.time >= 0 &&
        weights.risk >= 0 &&
        weights.reliability >= 0;
}

// Calculate the weighted cost of a route
double AdvancedRoutePlanner::calculateRouteCost(
    const Route& route,
    const RouteWeights& weights)
{
    const double INF =
        numeric_limits<double>::infinity();

    if (!route.available ||
        !isfinite(route.reliability) ||
        route.reliability <= 0.0 ||
        route.reliability > 1.0)
    {
        return INF;
    }

    double cost =
        weights.distance * route.distance +
        weights.fuel * route.fuelCost +
        weights.time * route.travelTime +
        weights.risk * route.risk +
        weights.reliability *
        (-log(route.reliability));

    if (!isfinite(cost) || cost < 0.0)
        return INF;

    return cost;
}

// Construct the reverse adjacency index
void AdvancedRoutePlanner::buildReverseGraph(
    const Galaxy& galaxy)
{
    indexedGalaxy = nullptr;

    int n = galaxy.getPlanetCount();

    reverseGraph.clear();
    reverseGraph.resize(n);

    const auto& graph =
        galaxy.getAdjacencyList();

    for (int u = 0; u < n; u++)
    {
        for (size_t i = 0;
            i < graph[u].size(); i++)
        {
            const Route& route = graph[u][i];

            if (route.to >= 0 && route.to < n)
            {
                reverseGraph[route.to].push_back(
                    { u, i }
                );
            }
        }
    }

    indexedGalaxy = &galaxy;
}

// Bidirectional multi-objective Dijkstra
PathResult AdvancedRoutePlanner::findBidirectionalRoute(
    const Galaxy& galaxy,
    int source,
    int destination,
    const RouteWeights& weights) const
{
    PathResult result;

    const double INF =
        numeric_limits<double>::infinity();

    int n = galaxy.getPlanetCount();

    if (source < 0 || source >= n ||
        destination < 0 || destination >= n ||
        !validateWeights(weights))
    {
        return result;
    }

    if (source == destination)
    {
        result.found = true;
        result.totalCost = 0;
        result.path.push_back(source);

        return result;
    }

    // Fall back to the reference algorithm
    // if the reverse index is unavailable
    if (indexedGalaxy != &galaxy ||
        reverseGraph.size() !=
        static_cast<size_t>(n))
    {
        return RoutePlanner::findOptimalRoute(
            galaxy,
            source,
            destination,
            weights
        );
    }

    const auto& graph =
        galaxy.getAdjacencyList();

    vector<double> forwardDist(n, INF);
    vector<double> backwardDist(n, INF);

    vector<int> forwardParent(n, -1);
    vector<int> backwardParent(n, -1);

    vector<const Route*>
        forwardRoute(n, nullptr);

    vector<const Route*>
        backwardRoute(n, nullptr);

    using QueueEntry = pair<double, int>;

    using MinQueue = priority_queue<
        QueueEntry,
        vector<QueueEntry>,
        greater<QueueEntry>
    >;

    MinQueue forwardQueue;
    MinQueue backwardQueue;

    forwardDist[source] = 0;
    backwardDist[destination] = 0;

    forwardQueue.push({ 0, source });
    backwardQueue.push({ 0, destination });

    double bestCost = INF;
    int meetingNode = -1;

    // Update the best complete path discovered
    auto updateBest = [&](int node)
        {
            if (isfinite(forwardDist[node]) &&
                isfinite(backwardDist[node]))
            {
                double candidate =
                    forwardDist[node] +
                    backwardDist[node];

                if (candidate < bestCost)
                {
                    bestCost = candidate;
                    meetingNode = node;
                }
            }
        };

    // Remove outdated priority queue entries
    auto removeStale = [](
        MinQueue& queue,
        const vector<double>& distances)
        {
            while (!queue.empty() &&
                queue.top().first >
                distances[queue.top().second])
            {
                queue.pop();
            }
        };

    while (!forwardQueue.empty() &&
        !backwardQueue.empty())
    {
        removeStale(forwardQueue, forwardDist);
        removeStale(backwardQueue, backwardDist);

        if (forwardQueue.empty() ||
            backwardQueue.empty())
        {
            break;
        }

        double forwardMinimum =
            forwardQueue.top().first;

        double backwardMinimum =
            backwardQueue.top().first;

        // Optimality-preserving stopping condition
        if (forwardMinimum + backwardMinimum
            >= bestCost)
        {
            break;
        }

        // Expand the direction with lower cost
        if (forwardMinimum <= backwardMinimum)
        {
            int u = forwardQueue.top().second;

            forwardQueue.pop();

            result.exploredNodes++;

            updateBest(u);

            for (const Route& route : graph[u])
            {
                int v = route.to;

                if (v < 0 || v >= n)
                    continue;

                double cost =
                    calculateRouteCost(
                        route, weights
                    );

                if (!isfinite(cost))
                    continue;

                double newCost =
                    forwardDist[u] + cost;

                if (newCost < forwardDist[v])
                {
                    forwardDist[v] = newCost;
                    forwardParent[v] = u;
                    forwardRoute[v] = &route;

                    forwardQueue.push(
                        { newCost, v }
                    );

                    updateBest(v);
                }
            }
        }
        else
        {
            int u = backwardQueue.top().second;

            backwardQueue.pop();

            result.exploredNodes++;

            updateBest(u);

            // Traverse incoming directed routes
            for (const auto& entry :
                reverseGraph[u])
            {
                int v = entry.first;
                size_t edgeIndex = entry.second;

                const Route& route =
                    graph[v][edgeIndex];

                double cost =
                    calculateRouteCost(
                        route, weights
                    );

                if (!isfinite(cost))
                    continue;

                double newCost =
                    backwardDist[u] + cost;

                if (newCost < backwardDist[v])
                {
                    backwardDist[v] = newCost;
                    backwardParent[v] = u;
                    backwardRoute[v] = &route;

                    backwardQueue.push(
                        { newCost, v }
                    );

                    updateBest(v);
                }
            }
        }
    }

    if (meetingNode == -1)
        return result;

    // Reconstruct the forward part
    vector<const Route*> completeRoutes;

    int current = meetingNode;

    while (current != -1)
    {
        result.path.push_back(current);

        if (forwardRoute[current] != nullptr)
        {
            completeRoutes.push_back(
                forwardRoute[current]
            );
        }

        current = forwardParent[current];
    }

    reverse(
        result.path.begin(),
        result.path.end()
    );

    reverse(
        completeRoutes.begin(),
        completeRoutes.end()
    );

    // Reconstruct the backward part
    current = meetingNode;

    while (backwardParent[current] != -1)
    {
        completeRoutes.push_back(
            backwardRoute[current]
        );

        current = backwardParent[current];

        result.path.push_back(current);
    }

    // Calculate complete route statistics
    result.found = true;
    result.totalCost = 0;

    for (const Route* route : completeRoutes)
    {
        result.routeIds.push_back(route->id);

        result.totalCost +=
            calculateRouteCost(*route, weights);

        result.totalDistance += route->distance;
        result.totalFuel += route->fuelCost;
        result.totalTime += route->travelTime;
        result.totalRisk += route->risk;

        result.totalReliability *=
            route->reliability;
    }

    return result;
}

// Select a search strategy based on graph size
PathResult AdvancedRoutePlanner::findAdaptiveRoute(
    const Galaxy& galaxy,
    int source,
    int destination,
    const RouteWeights& weights) const
{
    // Standard Dijkstra for smaller graphs
    if (galaxy.getPlanetCount() < 500)
    {
        return RoutePlanner::findOptimalRoute(
            galaxy,
            source,
            destination,
            weights
        );
    }

    // Bidirectional search for larger graphs
    return findBidirectionalRoute(
        galaxy,
        source,
        destination,
        weights
    );
}