#include "UncertaintyAnalyzer.h"

#include <iostream>
#include <cmath>
#include <algorithm>
#include <iomanip>

using namespace std;

UncertaintyResult UncertaintyAnalyzer::analyzeMission(
    const Mission& mission,
    const Spacecraft& spacecraft,
    const PathResult& route,
    double departureTime,
    const UncertaintyConfig& config)
{
    UncertaintyResult result;

    result.missionId = mission.id;
    result.spacecraftId = spacecraft.id;

    // Validate input parameters
    if (!route.found ||
        !isfinite(spacecraft.speed) ||
        spacecraft.speed <= 0 ||
        !isfinite(route.totalTime) ||
        route.totalTime < 0 ||
        !isfinite(departureTime) ||
        departureTime < 0 ||
        !isfinite(mission.deadline) ||
        mission.deadline < 0)
    {
        return result;
    }

    // Validate reliability values
    if (!isfinite(spacecraft.reliability) ||
        spacecraft.reliability < 0 ||
        spacecraft.reliability > 1 ||
        !isfinite(route.totalReliability) ||
        route.totalReliability < 0 ||
        route.totalReliability > 1)
    {
        return result;
    }

    // Validate uncertainty configuration
    if (!isfinite(config.travelTimeVariation) ||
        config.travelTimeVariation < 0 ||
        config.travelTimeVariation > 1 ||
        !(config.lowRiskThreshold >= 0 &&
            config.lowRiskThreshold <= config.mediumRiskThreshold &&
            config.mediumRiskThreshold <= config.highRiskThreshold &&
            config.highRiskThreshold <= 1))
    {
        return result;
    }

    // Calculate mission success probability
    result.successProbability =
        spacecraft.reliability *
        route.totalReliability;

    result.failureProbability =
        1.0 - result.successProbability;

    // Calculate expected travel duration
    result.expectedTravelTime =
        route.totalTime / spacecraft.speed;

    if (!isfinite(result.expectedTravelTime))
        return result;

    // Calculate travel time uncertainty interval
    result.minimumTravelTime =
        result.expectedTravelTime *
        (1.0 - config.travelTimeVariation);

    result.maximumTravelTime =
        result.expectedTravelTime *
        (1.0 + config.travelTimeVariation);

    result.expectedArrivalTime =
        departureTime + result.expectedTravelTime;

    if (!isfinite(result.maximumTravelTime) ||
        !isfinite(result.expectedArrivalTime))
    {
        return result;
    }

    // Calculate available time before the deadline
    double availableTime =
        mission.deadline - departureTime;

    // Estimate on-time probability using
    // a uniform travel time distribution
    if (availableTime >= result.maximumTravelTime)
    {
        result.onTimeProbability = 1.0;
    }
    else if (availableTime <= result.minimumTravelTime)
    {
        result.onTimeProbability = 0.0;
    }
    else
    {
        result.onTimeProbability =
            (availableTime - result.minimumTravelTime) /
            (result.maximumTravelTime -
                result.minimumTravelTime);
    }

    // Probability of successful and timely delivery
    result.successfulOnTimeProbability =
        result.successProbability *
        result.onTimeProbability;

    // Combined probability of failure or late arrival
    result.combinedRisk =
        1.0 - result.successfulOnTimeProbability;

    // Classify mission risk
    if (result.combinedRisk <= config.lowRiskThreshold)
    {
        result.riskLevel = "LOW";
    }
    else if (result.combinedRisk <=
        config.mediumRiskThreshold)
    {
        result.riskLevel = "MEDIUM";
    }
    else if (result.combinedRisk <=
        config.highRiskThreshold)
    {
        result.riskLevel = "HIGH";
    }
    else
    {
        result.riskLevel = "CRITICAL";
    }

    result.valid = true;

    return result;
}

// Display mission uncertainty statistics
void UncertaintyAnalyzer::displayResults(
    const UncertaintyResult& result)
{
    cout << "\n===== MISSION UNCERTAINTY ANALYSIS =====\n";

    if (!result.valid)
    {
        cout << "Invalid mission or route data." << endl;
        return;
    }

    cout << fixed << setprecision(4);

    cout << "Mission ID: "
        << result.missionId << endl;

    cout << "Spacecraft ID: "
        << result.spacecraftId << endl;

    cout << "Success probability: "
        << result.successProbability * 100
        << "%" << endl;

    cout << "Failure probability: "
        << result.failureProbability * 100
        << "%" << endl;

    cout << "Expected travel time: "
        << result.expectedTravelTime << endl;

    cout << "Minimum travel time: "
        << result.minimumTravelTime << endl;

    cout << "Maximum travel time: "
        << result.maximumTravelTime << endl;

    cout << "Expected arrival time: "
        << result.expectedArrivalTime << endl;

    cout << "On-time probability: "
        << result.onTimeProbability * 100
        << "%" << endl;

    cout << "Successful on-time probability: "
        << result.successfulOnTimeProbability * 100
        << "%" << endl;

    cout << "Combined risk: "
        << result.combinedRisk * 100
        << "%" << endl;

    cout << "Risk level: "
        << result.riskLevel << endl;

    cout << defaultfloat << setprecision(6);
}