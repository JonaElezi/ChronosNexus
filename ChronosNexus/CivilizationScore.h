#pragma once

// Normalized civilization performance indicators
// All indicators must be between 0 and 1.
struct CivilizationMetrics
{
    // Positive indicators
    double populationSurvival = 0;
    double resourceSecurity = 0;
    double economicGrowth = 0;
    double scientificProgress = 0;
    double territorialExpansion = 0;
    double missionSuccess = 0;

    // Negative indicators
    double transportationCost = 0;
    double resourceWaste = 0;
    double missionFailures = 0;
    double risk = 0;
    double energyConsumption = 0;
    double computationalCost = 0;
};

// Configurable scoring weights
struct CivilizationWeights
{
    double populationSurvival = 30;
    double resourceSecurity = 25;
    double economicGrowth = 10;
    double scientificProgress = 10;
    double territorialExpansion = 5;
    double missionSuccess = 20;

    double transportationCost = 10;
    double resourceWaste = 10;
    double missionFailures = 15;
    double risk = 15;
    double energyConsumption = 5;
    double computationalCost = 5;
};

struct CivilizationScoreResult
{
    double positiveScore = 0;
    double penaltyScore = 0;
    double finalScore = 0;
};

class CivilizationScore
{
public:
    static CivilizationScoreResult calculate(
        const CivilizationMetrics& metrics,
        const CivilizationWeights& weights =
        CivilizationWeights()
    );

    static void displayResults(
        const CivilizationMetrics& metrics,
        const CivilizationScoreResult& result
    );
};
