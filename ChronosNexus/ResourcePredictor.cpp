#include "ResourcePredictor.h"

#include <iostream>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <stdexcept>

using namespace std;

// Classify shortages according to their urgency
ShortageLevel ResourcePredictor::classifyShortage(
    double daysUntilMinimum)
{
    if (daysUntilMinimum <= 1)
        return ShortageLevel::Critical;

    if (daysUntilMinimum <= 7)
        return ShortageLevel::High;

    if (daysUntilMinimum <= 15)
        return ShortageLevel::Medium;

    if (isfinite(daysUntilMinimum))
        return ShortageLevel::Low;

    return ShortageLevel::None;
}

// Predict the future availability of a resource
ShortagePrediction ResourcePredictor::predictResource(
    int planetId,
    const Resource& resource,
    double forecastDays)
{
    // Validate prediction inputs
    if (!isfinite(forecastDays) ||
        forecastDays < 0 ||
        !isfinite(resource.quantity) ||
        !isfinite(resource.productionRate) ||
        !isfinite(resource.consumptionRate) ||
        !isfinite(resource.minimumRequired) ||
        !isfinite(resource.storageCapacity) ||
        resource.quantity < 0 ||
        resource.productionRate < 0 ||
        resource.consumptionRate < 0 ||
        resource.minimumRequired < 0 ||
        resource.storageCapacity < 0)
    {
        throw invalid_argument(
            "Invalid resource prediction parameters."
        );
    }

    ShortagePrediction prediction;

    prediction.planetId = planetId;
    prediction.resourceType = resource.type;

    prediction.currentQuantity = resource.quantity;
    prediction.productionRate = resource.productionRate;
    prediction.consumptionRate = resource.consumptionRate;
    prediction.importance = resource.importance;

    // Calculate daily resource balance
    prediction.netDailyChange =
        resource.productionRate -
        resource.consumptionRate;

    // Calculate the projected resource quantity
    double rawQuantity =
        resource.quantity +
        prediction.netDailyChange * forecastDays;

    prediction.predictedQuantity =
        max(0.0, rawQuantity);

    // Respect storage capacity when specified
    if (resource.storageCapacity > 0)
    {
        prediction.predictedQuantity = min(
            prediction.predictedQuantity,
            resource.storageCapacity
        );
    }

    // Detect an existing shortage
    if (resource.quantity < resource.minimumRequired)
    {
        prediction.daysUntilMinimum = 0;
    }

    // Calculate when the minimum reserve is reached
    if (prediction.netDailyChange < 0)
    {
        double dailyLoss =
            -prediction.netDailyChange;

        prediction.daysUntilMinimum = max(
            0.0,
            (resource.quantity -
                resource.minimumRequired) / dailyLoss
        );

        prediction.daysUntilDepletion =
            resource.quantity / dailyLoss;
    }
    else if (resource.quantity == 0)
    {
        prediction.daysUntilDepletion = 0;
    }

    // Detect shortages within the forecast horizon
    prediction.shortageExpected =
        resource.quantity < resource.minimumRequired ||
        prediction.predictedQuantity <
        resource.minimumRequired ||
        (prediction.netDailyChange < 0 &&
            prediction.daysUntilMinimum <= forecastDays);

    if (prediction.shortageExpected)
    {
        prediction.level = classifyShortage(
            prediction.daysUntilMinimum
        );

        // Include unmet consumption in the supply estimate
        prediction.recommendedSupply = max(
            0.0,
            resource.minimumRequired - rawQuantity
        );

        // Account for any immediate shortage
        prediction.recommendedSupply = max(
            prediction.recommendedSupply,
            resource.minimumRequired - resource.quantity
        );
    }

    return prediction;
}

// Analyze resources across the entire galaxy
PredictionResult ResourcePredictor::predictGalaxy(
    const Galaxy& galaxy,
    double forecastDays)
{
    if (!isfinite(forecastDays) || forecastDays < 0)
    {
        throw invalid_argument(
            "Invalid forecast horizon."
        );
    }

    auto start = chrono::steady_clock::now();

    PredictionResult result;

    for (const Planet& planet : galaxy.getPlanets())
    {
        for (const Resource& resource : planet.resources)
        {
            result.totalResourcesAnalyzed++;

            ShortagePrediction prediction =
                predictResource(
                    planet.id,
                    resource,
                    forecastDays
                );

            // Store only resources requiring attention
            if (!prediction.shortageExpected)
                continue;

            result.predictedShortages++;

            if (prediction.level ==
                ShortageLevel::Critical)
            {
                result.criticalShortages++;
            }

            result.predictions.push_back(prediction);
        }
    }

    // Prioritize urgent and important resources
    stable_sort(
        result.predictions.begin(),
        result.predictions.end(),

        [](const ShortagePrediction& a,
            const ShortagePrediction& b)
        {
            if (a.level != b.level)
                return a.level > b.level;

            if (a.daysUntilMinimum !=
                b.daysUntilMinimum)
            {
                return a.daysUntilMinimum <
                    b.daysUntilMinimum;
            }

            return a.importance > b.importance;
        }
    );

    auto end = chrono::steady_clock::now();

    result.executionTime =
        chrono::duration<double, milli>(
            end - start
        ).count();

    return result;
}

// Display predicted shortages and recommendations
void ResourcePredictor::displayResults(
    const PredictionResult& result)
{
    cout << "\n===== RESOURCE SHORTAGE PREDICTION =====\n";

    cout << "Resources analyzed: "
        << result.totalResourcesAnalyzed << endl;

    cout << "Predicted shortages: "
        << result.predictedShortages << endl;

    cout << "Critical shortages: "
        << result.criticalShortages << endl;

    for (const ShortagePrediction& prediction :
        result.predictions)
    {
        cout << "\nPlanet ID: "
            << prediction.planetId << endl;

        cout << "Resource: ";

        switch (prediction.resourceType)
        {
        case ResourceType::Food:
            cout << "Food";
            break;

        case ResourceType::Water:
            cout << "Water";
            break;

        case ResourceType::Energy:
            cout << "Energy";
            break;

        case ResourceType::Fuel:
            cout << "Fuel";
            break;

        case ResourceType::Medicine:
            cout << "Medicine";
            break;

        case ResourceType::RareMinerals:
            cout << "Rare Minerals";
            break;

        case ResourceType::ConstructionMaterials:
            cout << "Construction Materials";
            break;
        }

        cout << endl;

        cout << "Current quantity: "
            << prediction.currentQuantity << endl;

        cout << "Daily production: "
            << prediction.productionRate << endl;

        cout << "Daily consumption: "
            << prediction.consumptionRate << endl;

        cout << "Net daily change: "
            << prediction.netDailyChange << endl;

        cout << "Days until minimum reserve: ";

        if (isfinite(prediction.daysUntilMinimum))
            cout << prediction.daysUntilMinimum;
        else
            cout << "Not expected";

        cout << endl;

        cout << "Days until depletion: ";

        if (isfinite(prediction.daysUntilDepletion))
            cout << prediction.daysUntilDepletion;
        else
            cout << "Not expected";

        cout << endl;

        cout << "Predicted quantity: "
            << prediction.predictedQuantity << endl;

        cout << "Recommended supply: "
            << prediction.recommendedSupply << endl;

        cout << "Urgency: ";

        switch (prediction.level)
        {
        case ShortageLevel::Critical:
            cout << "CRITICAL";
            break;

        case ShortageLevel::High:
            cout << "HIGH";
            break;

        case ShortageLevel::Medium:
            cout << "MEDIUM";
            break;

        case ShortageLevel::Low:
            cout << "LOW";
            break;

        default:
            cout << "NONE";
        }

        cout << endl;
    }

    cout << "\nPrediction execution time: "
        << result.executionTime << " ms" << endl;
}