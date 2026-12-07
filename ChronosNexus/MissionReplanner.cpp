#include "MissionReplanner.h"
#include <iostream>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>
#include <chrono>

using namespace std;

// Identify missions directly affected by a dynamic event
bool MissionReplanner::isMissionAffected(
    const MissionAssignment& assignment,
    const DynamicEvent& event)
{
    // Completed missions must remain unchanged
    if (assignment.arrivalTime <= event.eventTime)
    {
        return false;
    }

    switch (event.type)
    {
        // Events affecting spacecraft availability
    case EventType::SpacecraftDestroyed:
    case EventType::SpacecraftFailure:
    {
        return assignment.spacecraftId ==
            event.spacecraftId;
    }

    // Events affecting route availability or safety
    case EventType::WormholeCollapse:
    case EventType::RouteBlocked:
    case EventType::PirateAttack:
    case EventType::RouteRiskIncrease:
    {
        const auto& routeIds =
            assignment.route.routeIds;

        return find(
            routeIds.begin(),
            routeIds.end(),
            event.routeId
        ) != routeIds.end();
    }

    default:
        return false;
    }
}

// Incrementally replan missions after a dynamic event
MissionReplanningResult MissionReplanner::replanMissions(
    const Galaxy& galaxy,
    const vector<Spacecraft>& spacecrafts,
    const vector<Mission>& missions,
    const ScheduleResult& previousSchedule,
    const DynamicEvent& event,
    const RouteWeights& weights)
{
    auto start = chrono::steady_clock::now();

    MissionReplanningResult result;

    result.statistics.totalMissions =
        static_cast<int>(missions.size());

    // Index missions for constant-time average lookup
    unordered_map<int, const Mission*> missionIndex;

    for (const Mission& mission : missions)
    {
        missionIndex[mission.id] = &mission;
    }

    // Index spacecraft and preserve their initial states
    vector<Spacecraft> updatedShips = spacecrafts;

    unordered_map<int, size_t> shipIndex;

    for (size_t i = 0; i < updatedShips.size(); i++)
    {
        shipIndex[updatedShips[i].id] = i;
    }

    // Store affected missions and spacecraft
    unordered_set<int> affectedIds;
    unordered_set<int> interruptedIds;
    unordered_set<int> previousMissionIds;

    unordered_map<int, double> invalidFrom;

    vector<Mission> missionsToReplan;

    // Identify directly affected assignments
    for (const MissionAssignment& assignment :
        previousSchedule.assignments)
    {
        previousMissionIds.insert(assignment.missionId);

        if (!isMissionAffected(assignment, event))
            continue;

        // Find the earliest invalid assignment for each ship
        auto it = invalidFrom.find(
            assignment.spacecraftId);

        if (it == invalidFrom.end() ||
            assignment.departureTime < it->second)
        {
            invalidFrom[assignment.spacecraftId] =
                assignment.departureTime;
        }
    }

    // Include previously unscheduled missions
    for (int missionId :
    previousSchedule.unscheduledMissions)
    {
        previousMissionIds.insert(missionId);
    }

    // Prevent unavailable spacecraft from receiving missions
    if (event.type == EventType::SpacecraftDestroyed ||
        event.type == EventType::SpacecraftFailure)
    {
        auto it = shipIndex.find(event.spacecraftId);

        if (it != shipIndex.end())
        {
            updatedShips[it->second].available = false;
        }
    }

    // Preserve valid assignments and identify invalid ones
    for (const MissionAssignment& assignment :
        previousSchedule.assignments)
    {
        bool completed =
            assignment.arrivalTime <= event.eventTime;

        bool affected = false;

        auto invalidIt = invalidFrom.find(
            assignment.spacecraftId);

        // Include dependent missions of the same spacecraft
        if (!completed &&
            invalidIt != invalidFrom.end() &&
            assignment.departureTime >= invalidIt->second)
        {
            affected = true;
        }

        auto missionIt = missionIndex.find(
            assignment.missionId);

        auto shipIt = shipIndex.find(
            assignment.spacecraftId);

        if (affected)
        {
            affectedIds.insert(assignment.missionId);

            result.affectedMissionIds.push_back(
                assignment.missionId);

            // Missions already in progress cannot be
            // restarted without knowing spacecraft position
            if (assignment.departureTime < event.eventTime)
            {
                interruptedIds.insert(assignment.missionId);

                result.interruptedMissionIds.push_back(
                    assignment.missionId);

                result.statistics.interruptedMissions++;

                if (shipIt != shipIndex.end())
                {
                    updatedShips[shipIt->second].available =
                        false;
                }
            }
            else if (missionIt != missionIndex.end())
            {
                missionsToReplan.push_back(
                    *missionIt->second);
            }

            continue;
        }

        // Preserve unaffected and completed assignments
        result.updatedSchedule.assignments.push_back(
            assignment);

        result.updatedSchedule.totalCost +=
            assignment.totalCost;

        result.updatedSchedule.totalFuelUsed +=
            assignment.fuelUsed;

        if (completed)
        {
            result.statistics.completedMissions++;
        }
        else
        {
            result.statistics.unchangedMissions++;
        }

        // Reconstruct spacecraft state after preserved missions
        if (shipIt != shipIndex.end())
        {
            Spacecraft& ship =
                updatedShips[shipIt->second];

            ship.currentFuel -= assignment.fuelUsed;

            if (assignment.arrivalTime >= ship.availableTime)
            {
                ship.availableTime =
                    assignment.arrivalTime;

                if (!assignment.route.path.empty())
                {
                    ship.currentLocation =
                        assignment.route.path.back();
                }
            }
        }
    }

    // Prevent scheduling missions before the event time
    for (Spacecraft& ship : updatedShips)
    {
        ship.availableTime = max(
            ship.availableTime,
            event.eventTime
        );
    }

    result.statistics.affectedMissions =
        static_cast<int>(affectedIds.size());

    // Preserve previously unscheduled missions
    for (int missionId :
    previousSchedule.unscheduledMissions)
    {
        result.updatedSchedule.unscheduledMissions
            .push_back(missionId);
    }

    // Identify newly introduced missions
    for (const Mission& mission : missions)
    {
        if (previousMissionIds.find(mission.id) ==
            previousMissionIds.end())
        {
            missionsToReplan.push_back(mission);

            result.statistics.newMissions++;
        }
    }

    // Replan only affected and newly introduced missions
    ScheduleResult newSchedule =
        MissionScheduler::scheduleMissions(
            galaxy,
            updatedShips,
            missionsToReplan,
            weights
        );

    // Count successfully replanned existing missions
    for (const MissionAssignment& assignment :
        newSchedule.assignments)
    {
        if (affectedIds.count(assignment.missionId))
        {
            result.statistics.replannedMissions++;
        }

        result.updatedSchedule.assignments.push_back(
            assignment);
    }

    // Include missions that could not be rescheduled
    for (int missionId : newSchedule.unscheduledMissions)
    {
        result.updatedSchedule.unscheduledMissions
            .push_back(missionId);
    }

    // Record interrupted missions as unsuccessful
    for (int missionId : interruptedIds)
    {
        result.updatedSchedule.unscheduledMissions
            .push_back(missionId);
    }

    // Update scheduling totals
    result.updatedSchedule.totalCost +=
        newSchedule.totalCost;

    result.updatedSchedule.totalFuelUsed +=
        newSchedule.totalFuelUsed;

    result.updatedSchedule.scheduledCount =
        static_cast<int>(
            result.updatedSchedule.assignments.size());

    result.updatedSchedule.unscheduledCount =
        static_cast<int>(
            result.updatedSchedule.unscheduledMissions.size());

    result.statistics.failedMissions =
        newSchedule.unscheduledCount +
        result.statistics.interruptedMissions;

    // Sort assignments chronologically
    sort(
        result.updatedSchedule.assignments.begin(),
        result.updatedSchedule.assignments.end(),
        [](const MissionAssignment& a,
            const MissionAssignment& b)
        {
            return a.departureTime < b.departureTime;
        }
    );

    // Measure replanning execution time
    auto end = chrono::steady_clock::now();

    result.statistics.executionTime =
        chrono::duration<double, milli>(
            end - start).count();

    return result;
}

// Display dynamic mission replanning statistics
void MissionReplanner::displayResults(
    const MissionReplanningResult& result)
{
    const auto& stats = result.statistics;

    cout << "\n===== DYNAMIC MISSION REPLANNING =====\n";

    cout << "Total missions: "
        << stats.totalMissions << endl;

    cout << "Affected missions: "
        << stats.affectedMissions << endl;

    cout << "Unchanged missions: "
        << stats.unchangedMissions << endl;

    cout << "Completed missions: "
        << stats.completedMissions << endl;

    cout << "Interrupted missions: "
        << stats.interruptedMissions << endl;

    cout << "New missions: "
        << stats.newMissions << endl;

    cout << "Successfully replanned missions: "
        << stats.replannedMissions << endl;

    cout << "Failed missions during replanning: "
        << stats.failedMissions << endl;

    cout << "Final scheduled missions: "
        << result.updatedSchedule.scheduledCount << endl;

    cout << "Final unscheduled missions: "
        << result.updatedSchedule.unscheduledCount << endl;

    cout << "Total planned cost: "
        << result.updatedSchedule.totalCost << endl;

    cout << "Total planned fuel: "
        << result.updatedSchedule.totalFuelUsed << endl;

    cout << "Replanning execution time: "
        << stats.executionTime << " ms" << endl;

    cout << "\nAffected mission IDs: ";

    for (int id : result.affectedMissionIds)
    {
        cout << id << " ";
    }

    cout << "\nInterrupted mission IDs: ";

    for (int id : result.interruptedMissionIds)
    {
        cout << id << " ";
    }

    cout << endl;
}