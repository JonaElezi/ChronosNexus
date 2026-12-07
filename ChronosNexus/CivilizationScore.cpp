#include "CivilizationScore.h"
#include <iostream>
#include <iomanip>
#include <cmath>
#include <stdexcept>

using namespace std;

// Validate normalized performance indicators
static double weightedValue(double value, double weight)
{
    if (!isfinite(value) || value < 0 || value > 1)
    {
        throw invalid_argument("Invalid civilization metric");
    }

    if (!isfinite(weight) || weight < 0)
    {
        throw invalid_argument("Invalid civilization weight");
    }

    return value * weight;
}

// Calculate the overall civilization score
CivilizationScoreResult CivilizationScore::calculate(
    const CivilizationMetrics& metrics,
    const CivilizationWeights& weights)
{
    CivilizationScoreResult result;

    // Calculate positive contributions
    result.positiveScore =
        weightedValue(metrics.populationSurvival,
            weights.populationSurvival) +
        weightedValue(metrics.resourceSecurity,
            weights.resourceSecurity) +
        weightedValue(metrics.economicGrowth,
            weights.economicGrowth) +
        weightedValue(metrics.scientificProgress,
            weights.scientificProgress) +
        weightedValue(metrics.territorialExpansion,
            weights.territorialExpansion) +
        weightedValue(metrics.missionSuccess,
            weights.missionSuccess);

    // Calculate negative contributions
    result.penaltyScore =
        weightedValue(metrics.transportationCost,
            weights.transportationCost) +
        weightedValue(metrics.resourceWaste,
            weights.resourceWaste) +
        weightedValue(metrics.missionFailures,
            weights.missionFailures) +
        weightedValue(metrics.risk,
            weights.risk) +
        weightedValue(metrics.energyConsumption,
            weights.energyConsumption) +
        weightedValue(metrics.computationalCost,
            weights.computationalCost);

    // Final optimization objective
    result.finalScore =
        result.positiveScore - result.penaltyScore;

    return result;
}

// Display detailed civilization performance
void CivilizationScore::displayResults(
    const CivilizationMetrics& metrics,
    const CivilizationScoreResult& result)
{
    cout << "\n===== CIVILIZATION SCORE =====\n";

    cout << fixed << setprecision(4);

    cout << "\n--- POSITIVE INDICATORS ---\n";

    cout << "Population survival: "
        << metrics.populationSurvival * 100 << "%\n";

    cout << "Resource security: "
        << metrics.resourceSecurity * 100 << "%\n";

    cout << "Economic growth: "
        << metrics.economicGrowth * 100 << "%\n";

    cout << "Scientific progress: "
        << metrics.scientificProgress * 100 << "%\n";

    cout << "Territorial expansion: "
        << metrics.territorialExpansion * 100 << "%\n";

    cout << "Mission success: "
        << metrics.missionSuccess * 100 << "%\n";

    cout << "\n--- NEGATIVE INDICATORS ---\n";

    cout << "Transportation cost: "
        << metrics.transportationCost * 100 << "%\n";

    cout << "Resource waste: "
        << metrics.resourceWaste * 100 << "%\n";

    cout << "Mission failures: "
        << metrics.missionFailures * 100 << "%\n";

    cout << "Risk: "
        << metrics.risk * 100 << "%\n";

    cout << "Energy consumption: "
        << metrics.energyConsumption * 100 << "%\n";

    cout << "Computational cost: "
        << metrics.computationalCost * 100 << "%\n";

    cout << "\n--- FINAL EVALUATION ---\n";

    cout << "Positive score: "
        << result.positiveScore << endl;

    cout << "Penalty score: "
        << result.penaltyScore << endl;

    cout << "FINAL CIVILIZATION SCORE: "
        << result.finalScore << endl;
}