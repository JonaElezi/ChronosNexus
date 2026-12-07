#pragma once

#include <vector>
#include "Galaxy.h"
#include "ResourcePredictor.h"
#include "MissionScheduler.h"
#include "Mission.h"
#include "Spacecraft.h"
#include "RoutePlanner.h"
#include "MetaOptimizer.h"

// Represents a planned proactive resource delivery
struct ProactiveDelivery
{
    int missionId = -1;
    int sourcePlanet = -1;
    int destinationPlanet = -1;

    ResourceType resourceType = ResourceType::Food;

    double amount = 0;
    double deadline = 0;
    double transportCost = 0;

    ShortageLevel urgency = ShortageLevel::None;

    PathResult route;
};

// Aggregated proactive planning results
struct ProactiveSupplyResult
{
    std::vector<ProactiveDelivery> deliveries;
    std::vector<Mission> missions;

    ScheduleResult schedule;

    int shortagesAnalyzed = 0;
    int shortagesCovered = 0;
    int partiallyCoveredShortages = 0;
    int uncoveredShortages = 0;

    double totalRequiredSupply = 0;
    double totalPlannedSupply = 0;
    double totalScheduledSupply = 0;
    double remainingShortage = 0;

    double executionTime = 0;

    // Indicates whether proactive planning was interrupted
    bool budgetExceeded = false;
};

// Converts predicted shortages into supply missions
class ProactiveSupplyPlanner
{
public:

    static ProactiveSupplyResult planSupplies(
        const Galaxy& galaxy,
        const PredictionResult& predictions,
        const std::vector<Spacecraft>& spacecrafts,
        const RouteWeights& weights,
        double forecastDays = 30.0,
        int firstMissionId = 10000,
        MetaOptimizer* optimizer = nullptr
    );

    static void displayResults(
        const ProactiveSupplyResult& result
    );
};
