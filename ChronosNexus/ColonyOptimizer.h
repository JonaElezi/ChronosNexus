#pragma once

#include <vector>
#include "Facility.h"

struct DevelopmentWeights
{
    double resourceWeight = 1.0;
    double populationWeight = 1.0;
    double energyWeight = 1.0;
    double strategicWeight = 1.0;
    double timeWeight = 0.1;
};

struct DevelopmentResult
{
    std::vector<Facility> selectedFacilities;

    int totalCost = 0;
    int remainingBudget = 0;

    double totalBenefit = 0;
    double totalConstructionTime = 0;
};

class ColonyOptimizer
{
public:

    static double calculateBenefit(
        const Facility& facility,
        const DevelopmentWeights& weights
    );

    static DevelopmentResult optimizeDevelopment(
        const std::vector<Facility>& facilities,
        int budget,
        const DevelopmentWeights& weights
    );
};
