#pragma once

#include <string>
#include "RoutePlanner.h"
#include "Spacecraft.h"
#include "Mission.h"

// Configurable assumptions for travel uncertainty
struct UncertaintyConfig
{
    double travelTimeVariation = 0.20;

    double lowRiskThreshold = 0.10;
    double mediumRiskThreshold = 0.30;
    double highRiskThreshold = 0.60;
};

// Results of mission uncertainty analysis
struct UncertaintyResult
{
    bool valid = false;

    int missionId = -1;
    int spacecraftId = -1;

    double successProbability = 0;
    double failureProbability = 0;

    double expectedTravelTime = 0;
    double minimumTravelTime = 0;
    double maximumTravelTime = 0;

    double expectedArrivalTime = 0;

    double onTimeProbability = 0;
    double successfulOnTimeProbability = 0;

    double combinedRisk = 0;

    std::string riskLevel = "UNKNOWN";
};

// Analyze mission reliability and travel uncertainty
class UncertaintyAnalyzer
{
public:
    static UncertaintyResult analyzeMission(
        const Mission& mission,
        const Spacecraft& spacecraft,
        const PathResult& route,
        double departureTime,
        const UncertaintyConfig& config =
        UncertaintyConfig()
    );

    static void displayResults(
        const UncertaintyResult& result
    );
};
