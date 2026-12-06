#pragma once

#include <vector>
#include "Galaxy.h"
#include "IncrementalReplanner.h"
#include "DynamicEvent.h"

struct BenchmarkResult
{
    int totalPlans = 0;

    // Number of plans evaluated by full replanning
    int fullBenchmarkPlans = 0;

    // Indicates whether the full benchmark uses a sample
    bool sampledBenchmark = false;

    // Execution times for equivalent sample workloads
    double sampleIndexedTime = 0;
    double sampleHybridTime = 0;

    int affectedPlans = 0;

    double fullReplanningTime = 0;
    double selectiveReplanningTime = 0;
    double indexedReplanningTime = 0;

    double indexBuildTime = 0;

    // Hybrid optimization statistics
    double hybridReplanningTime = 0;
    double reverseGraphBuildTime = 0;

    double hybridSpeedupVsFull = 0;
    double hybridSpeedupVsIndexed = 0;

    bool hybridResultsMatch = false;

    double speedupVsFull = 0;
    double speedupVsSelective = 0;

    bool resultsMatch = false;
};

class PerformanceBenchmark
{
public:

    // Compare all three replanning strategies
    static BenchmarkResult runBenchmark(
        const Galaxy& galaxy,
        const std::vector<RoutePlan>& initialPlans,
        const DynamicEvent& event
    );

    // Display benchmark results
    static void displayResults(
        const BenchmarkResult& result
    );

private:

    // Verify correctness of calculated routes
    static bool compareResults(
        const std::vector<RoutePlan>& first,
        const std::vector<RoutePlan>& second
    );
};
