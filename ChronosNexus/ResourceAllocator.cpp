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
    const RouteWeights& weights,
    MetaOptimizer* optimizer)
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

    // Calculate the initial total resource deficit
    for (const auto& consumer : consumers)
    {
        result.remainingDeficit += consumer.amount;
    }

    // Greedy resource allocation
    for (auto& consumer : consumers)
    {
        while (consumer.amount > 0)
        {
            // Stop allocation when the computational budget is exhausted
            if (optimizer && !optimizer->isBudgetAvailable())
            {
                optimizer->markBudgetExceeded();
                result.budgetExceeded = true;

                return result;
            }
            int bestSupplier = -1;

            double bestCost =
                numeric_limits<double>::infinity();

            PathResult bestRoute;

            for (int i = 0; i < suppliers.size(); i++)
            {
                if (suppliers[i].amount <= 0)
                    continue;
                // Search using the shared computational budget
                PathResult route =
                    RoutePlanner::findOptimalRoute(
                        galaxy,
                        suppliers[i].planetId,
                        consumer.planetId,
                        weights,
                        optimizer);

                // Preserve completed allocations if the search is interrupted
                if (route.budgetExceeded)
                {
                    result.budgetExceeded = true;

                    return result;
                }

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
            result.remainingDeficit -= amount;
            result.totalTransportCost +=
                transfer.transportCost;
        }
    }

    return result;
}