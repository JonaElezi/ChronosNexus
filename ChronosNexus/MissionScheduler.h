#pragma once

#include <vector>
#include "Galaxy.h"
#include "Spacecraft.h"
#include "Mission.h"
#include "RoutePlanner.h"

struct MissionAssignment
{
    int missionId = -1;
    int spacecraftId = -1;

    double departureTime = 0;
    double arrivalTime = 0;

    double fuelUsed = 0;
    double totalCost = 0;

    PathResult route;
};

struct ScheduleResult
{
    std::vector<MissionAssignment> assignments;
    std::vector<int> unscheduledMissions;

    int scheduledCount = 0;
    int unscheduledCount = 0;

    double totalCost = 0;
    double totalFuelUsed = 0;
};

class MissionScheduler
{
public:
    static ScheduleResult scheduleMissions(
        const Galaxy& galaxy,
        std::vector<Spacecraft> spacecrafts,
        std::vector<Mission> missions,
        const RouteWeights& weights
    );
};