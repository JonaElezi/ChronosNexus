#pragma once

#include <vector>
#include "Galaxy.h"
#include "Spacecraft.h"
#include "Mission.h"
#include "MissionScheduler.h"
#include "DynamicEvent.h"

// Statistics for incremental mission replanning
struct MissionReplanningStatistics
{
    int totalMissions = 0;
    int affectedMissions = 0;
    int unchangedMissions = 0;
    int replannedMissions = 0;
    int failedMissions = 0;
    int completedMissions = 0;
    int interruptedMissions = 0;
    int newMissions = 0;

    double executionTime = 0;
};

// Result of dynamic mission replanning
struct MissionReplanningResult
{
    ScheduleResult updatedSchedule;

    MissionReplanningStatistics statistics;

    std::vector<int> affectedMissionIds;
    std::vector<int> interruptedMissionIds;
};

class MissionReplanner
{
public:

    // Identify assignments affected by a dynamic event
    static bool isMissionAffected(
        const MissionAssignment& assignment,
        const DynamicEvent& event
    );

    // Replan affected missions while preserving valid assignments
    static MissionReplanningResult replanMissions(
        const Galaxy& galaxy,
        const std::vector<Spacecraft>& spacecrafts,
        const std::vector<Mission>& missions,
        const ScheduleResult& previousSchedule,
        const DynamicEvent& event,
        const RouteWeights& weights
    );

    // Display replanning statistics
    static void displayResults(
        const MissionReplanningResult& result
    );
};
