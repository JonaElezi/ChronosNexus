#pragma once

#include <vector>
#include <limits>
#include "Galaxy.h"

// Classification of predicted resource shortages
enum class ShortageLevel
{
    None,
    Low,
    Medium,
    High,
    Critical
};

// Stores the prediction for an individual resource
struct ShortagePrediction
{
    int planetId = -1;

    ResourceType resourceType = ResourceType::Food;

    double currentQuantity = 0;
    double productionRate = 0;
    double consumptionRate = 0;
    double netDailyChange = 0;

    double daysUntilMinimum =
        std::numeric_limits<double>::infinity();

    double daysUntilDepletion =
        std::numeric_limits<double>::infinity();

    double predictedQuantity = 0;
    double recommendedSupply = 0;
    double importance = 1;

    bool shortageExpected = false;

    ShortageLevel level = ShortageLevel::None;
};

// Aggregated prediction statistics
struct PredictionResult
{
    std::vector<ShortagePrediction> predictions;

    int totalResourcesAnalyzed = 0;
    int predictedShortages = 0;
    int criticalShortages = 0;

    double executionTime = 0;
};

// Predict future resource shortages
class ResourcePredictor
{
public:

    static ShortagePrediction predictResource(
        int planetId,
        const Resource& resource,
        double forecastDays
    );

    static PredictionResult predictGalaxy(
        const Galaxy& galaxy,
        double forecastDays = 30.0
    );

    static void displayResults(
        const PredictionResult& result
    );

private:

    static ShortageLevel classifyShortage(
        double daysUntilMinimum
    );
};
