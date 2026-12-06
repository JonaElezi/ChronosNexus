#include "MissionScheduler.h"
#include <algorithm>
#include <limits>

using namespace std;

ScheduleResult MissionScheduler::scheduleMissions(
    const Galaxy& galaxy,
    vector<Spacecraft> spacecrafts,
    vector<Mission> missions,
    const RouteWeights& weights)
{
    ScheduleResult result;

    // Sort missions by priority and deadline
    sort(missions.begin(), missions.end(),
        [](const Mission& a, const Mission& b)
        {
            if (a.priority != b.priority)
                return a.priority > b.priority;

            return a.deadline < b.deadline;
        });

    // Process each mission
    for (const Mission& mission : missions)
    {
        int bestShip = -1;

        double bestCost =
            numeric_limits<double>::infinity();

        MissionAssignment bestAssignment;

        // Calculate the route only once per mission
        PathResult route = RoutePlanner::findOptimalRoute(
            galaxy,
            mission.origin,
            mission.destination,
            weights
        );

        if (!route.found)
        {
            result.unscheduledMissions.push_back(mission.id);
            result.unscheduledCount++;
            continue;
        }

        // Verify that every route segment supports the cargo
        bool sufficientRouteCapacity = true;

        const auto& adjacencyList =
            galaxy.getAdjacencyList();

        for (size_t j = 0; j < route.routeIds.size(); j++)
        {
            int from = route.path[j];
            int routeId = route.routeIds[j];

            bool validSegment = false;

            for (const Route& edge : adjacencyList[from])
            {
                if (edge.id == routeId)
                {
                    validSegment =
                        edge.available &&
                        edge.capacity >= mission.cargoAmount;

                    break;
                }
            }

            if (!validSegment)
            {
                sufficientRouteCapacity = false;
                break;
            }
        }

        if (!sufficientRouteCapacity)
        {
            result.unscheduledMissions.push_back(mission.id);
            result.unscheduledCount++;
            continue;
        }

        // Find the best available spacecraft
        for (int i = 0; i < spacecrafts.size(); i++)
        {
            const Spacecraft& ship = spacecrafts[i];

            if (!ship.available)
                continue;

            if (ship.currentLocation != mission.origin)
                continue;

            if (ship.cargoCapacity < mission.cargoAmount)
                continue;

            if (ship.speed <= 0 ||
                ship.speed < mission.minimumSpeed)
                continue;

            if (ship.currentFuel < route.totalFuel)
                continue;

            double reliability =
                ship.reliability * route.totalReliability;

            if (reliability < mission.minimumReliability)
                continue;

            double departure = ship.availableTime;

            double arrival =
                departure + route.totalTime / ship.speed;

            if (arrival > mission.deadline)
                continue;

            double cost =
                route.totalCost +
                ship.operatingCost *
                (arrival - departure);

            if (cost < bestCost)
            {
                bestCost = cost;
                bestShip = i;

                bestAssignment.missionId = mission.id;
                bestAssignment.spacecraftId = ship.id;
                bestAssignment.departureTime = departure;
                bestAssignment.arrivalTime = arrival;
                bestAssignment.fuelUsed = route.totalFuel;
                bestAssignment.totalCost = cost;
                bestAssignment.route = route;
            }
        }

        // Assign mission to the selected spacecraft
        if (bestShip != -1)
        {
            result.assignments.push_back(bestAssignment);

            result.scheduledCount++;

            result.totalCost += bestAssignment.totalCost;
            result.totalFuelUsed += bestAssignment.fuelUsed;

            spacecrafts[bestShip].currentFuel -=
                bestAssignment.fuelUsed;

            spacecrafts[bestShip].availableTime =
                bestAssignment.arrivalTime;

            spacecrafts[bestShip].currentLocation =
                mission.destination;
        }
        else
        {
            result.unscheduledMissions.push_back(mission.id);

            result.unscheduledCount++;
        }
    }

    return result;
}