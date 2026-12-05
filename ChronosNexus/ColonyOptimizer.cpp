#include "ColonyOptimizer.h"
#include <algorithm>
#include <stdexcept>

using namespace std;

// Calculate the weighted benefit of a facility
double ColonyOptimizer::calculateBenefit(
    const Facility& facility,
    const DevelopmentWeights& weights)
{
    return
        facility.resourceImpact * weights.resourceWeight +
        facility.populationImpact * weights.populationWeight +
        facility.energyImpact * weights.energyWeight +
        facility.strategicValue * weights.strategicWeight -
        facility.constructionTime * weights.timeWeight;
}

// 0/1 Knapsack using Dynamic Programming
DevelopmentResult ColonyOptimizer::optimizeDevelopment(
    const vector<Facility>& facilities,
    int budget,
    const DevelopmentWeights& weights)
{
    if (budget < 0)
        throw invalid_argument("Invalid budget");

    DevelopmentResult result;

    int n = static_cast<int>(facilities.size());

    vector<vector<double>> dp(
        n + 1, vector<double>(budget + 1, 0));

    // Fill the dynamic programming table
    for (int i = 1; i <= n; i++)
    {
        int cost = facilities[i - 1].constructionCost;

        if (cost < 0)
            throw invalid_argument("Invalid construction cost");

        double benefit = calculateBenefit(
            facilities[i - 1], weights);

        for (int b = 0; b <= budget; b++)
        {
            // Option 1: Do not select the facility
            dp[i][b] = dp[i - 1][b];

            // Option 2: Select the facility
            if (cost <= b)
            {
                dp[i][b] = max(
                    dp[i][b],
                    dp[i - 1][b - cost] + benefit);
            }
        }
    }

    // Reconstruct the selected facilities
    int remaining = budget;

    for (int i = n; i > 0; i--)
    {
        if (dp[i][remaining] > dp[i - 1][remaining])
        {
            const Facility& facility = facilities[i - 1];

            result.selectedFacilities.push_back(facility);

            result.totalCost += facility.constructionCost;

            result.totalConstructionTime +=
                facility.constructionTime;

            remaining -= facility.constructionCost;
        }
    }

    reverse(
        result.selectedFacilities.begin(),
        result.selectedFacilities.end());

    result.totalBenefit = dp[n][budget];

    result.remainingBudget = budget - result.totalCost;

    return result;
}