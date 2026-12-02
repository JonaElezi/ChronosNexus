#include "ResourceAllocator.h"
#include <algorithm>
#include <limits>

using namespace std;

struct ResourceBalance
{
    int planetId;
    double amount;
    double priority;
};

AllocationResult ResourceAllocator::allocateResources(
    const Galaxy& galaxy,
    ResourceType type,
    const RouteWeights& weights)
{
    AllocationResult result;

    vector<ResourceBalance> suppliers;
    vector<ResourceBalance> consumers;

    const auto& planets = galaxy.getPlanets();

    // Identify surplus and deficit
    for (const Planet& planet : planets)
    {
        for (const Resource& resource : planet.resources)
        {
            if (resource.type != type)
                continue;

            double balance =
                resource.quantity - resource.minimumRequired;

            if (balance > 0)
            {
                suppliers.push_back({
                    planet.id,
                    balance,
                    resource.importance
                    });
            }
            else if (balance < 0)
            {
                consumers.push_back({
                    planet.id,
                    -balance,
                    resource.importance
                    });
            }
        }
    }

    // Sort consumers by priority
    sort(consumers.begin(), consumers.end(),
        [](const ResourceBalance& a,
            const ResourceBalance& b)
        {
            if (a.priority == b.priority)
                return a.amount > b.amount;

            return a.priority > b.priority;
        });

    // Greedy resource allocation
    for (auto& consumer : consumers)
    {
        while (consumer.amount > 0)
        {
            int bestSupplier = -1;

            double bestCost =
                numeric_limits<double>::infinity();

            PathResult bestRoute;

            for (int i = 0; i < suppliers.size(); i++)
            {
                if (suppliers[i].amount <= 0)
                    continue;

                PathResult route =
                    RoutePlanner::findOptimalRoute(
                        galaxy,
                        suppliers[i].planetId,
                        consumer.planetId,
                        weights);

                if (route.found &&
                    route.totalCost < bestCost)
                {
                    bestCost = route.totalCost;
                    bestSupplier = i;
                    bestRoute = route;
                }
            }

            if (bestSupplier == -1)
                break;

            double amount = min(
                suppliers[bestSupplier].amount,
                consumer.amount);

            ResourceTransfer transfer;

            transfer.sourcePlanet =
                suppliers[bestSupplier].planetId;

            transfer.destinationPlanet =
                consumer.planetId;

            transfer.type = type;
            transfer.amount = amount;
            transfer.transportCost = amount * bestCost;
            transfer.route = bestRoute;

            result.transfers.push_back(transfer);

            suppliers[bestSupplier].amount -= amount;
            consumer.amount -= amount;

            result.totalTransferred += amount;
            result.totalTransportCost +=
                transfer.transportCost;
        }

        result.remainingDeficit += consumer.amount;
    }

    return result;
}