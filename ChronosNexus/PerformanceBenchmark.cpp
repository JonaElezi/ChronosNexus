#include "PerformanceBenchmark.h"
#include "EventManager.h"
#include "AdvancedRoutePlanner.h"

#include <iostream>
#include <chrono>
#include <cmath>
#include <iomanip>
#include <algorithm>

using namespace std;

// Compare four replanning strategies
BenchmarkResult PerformanceBenchmark::runBenchmark(
    const Galaxy& galaxy,
    const vector<RoutePlan>& initialPlans,
    const DynamicEvent& event)
{
    BenchmarkResult result;

    result.totalPlans =
        static_cast<int>(initialPlans.size());

    // Limit expensive baseline searches on extreme datasets
    result.sampledBenchmark =
        initialPlans.size() > 5000;

    result.fullBenchmarkPlans =
        result.sampledBenchmark
        ? 100
        : result.totalPlans;

    Galaxy benchmarkGalaxy = galaxy;

    EventManager eventManager;

    if (!eventManager.applyEvent(benchmarkGalaxy, event))
    {
        cout << "Benchmark failed: Invalid event." << endl;
        return result;
    }

    // Prepare identical workloads for optimized strategies
    vector<RoutePlan> selectivePlans = initialPlans;
    vector<RoutePlan> indexedPlans = initialPlans;
    vector<RoutePlan> hybridPlans = initialPlans;

    // Prepare the baseline workload
    vector<RoutePlan> fullPlans(
        initialPlans.begin(),
        initialPlans.begin() + result.fullBenchmarkPlans
    );

    vector<RoutePlan> sampleIndexedPlans = fullPlans;
    vector<RoutePlan> sampleHybridPlans = fullPlans;

    IncrementalReplanner indexedReplanner;

    // Measure route index construction
    auto indexStart = chrono::steady_clock::now();

    indexedReplanner.buildIndex(indexedPlans);

    auto indexEnd = chrono::steady_clock::now();

    result.indexBuildTime =
        chrono::duration<double, milli>(
            indexEnd - indexStart
        ).count();

    IncrementalReplanner hybridReplanner =
        indexedReplanner;

    AdvancedRoutePlanner advancedPlanner;

    // Build reverse graph once
    auto reverseStart = chrono::steady_clock::now();

    if (benchmarkGalaxy.getPlanetCount() >= 500)
    {
        advancedPlanner.buildReverseGraph(
            benchmarkGalaxy
        );
    }

    auto reverseEnd = chrono::steady_clock::now();

    result.reverseGraphBuildTime =
        chrono::duration<double, milli>(
            reverseEnd - reverseStart
        ).count();

    // Strategy 1: Full replanning baseline
    cout << "\nRunning full replanning baseline on "
        << result.fullBenchmarkPlans
        << " plans..." << endl;

    auto fullStart = chrono::steady_clock::now();

    for (RoutePlan& plan : fullPlans)
    {
        plan.result = RoutePlanner::findOptimalRoute(
            benchmarkGalaxy,
            plan.source,
            plan.destination,
            plan.weights
        );
    }

    auto fullEnd = chrono::steady_clock::now();

    result.fullReplanningTime =
        chrono::duration<double, milli>(
            fullEnd - fullStart
        ).count();

    // Strategy 2: Selective replanning
    ReplanningStatistics selectiveStats =
        IncrementalReplanner::replanAffectedRoutes(
            benchmarkGalaxy,
            selectivePlans,
            event
        );

    result.selectiveReplanningTime =
        selectiveStats.executionTime;

    // Strategy 3: Indexed replanning
    ReplanningStatistics indexedStats =
        indexedReplanner.replanIndexedRoutes(
            benchmarkGalaxy,
            indexedPlans,
            event
        );

    result.indexedReplanningTime =
        indexedStats.executionTime;

    result.affectedPlans =
        indexedStats.affectedPlans;

    // Strategy 4: Hybrid adaptive indexed replanning
    ReplanningStatistics hybridStats =
        hybridReplanner.replanIndexedRoutes(
            benchmarkGalaxy,
            hybridPlans,
            event,
            &advancedPlanner
        );

    result.hybridReplanningTime =
        hybridStats.executionTime;

    // Validate optimized strategies on the entire dataset
    result.resultsMatch =
        compareResults(selectivePlans, indexedPlans) &&
        selectiveStats.affectedPlans ==
        indexedStats.affectedPlans;

    result.hybridResultsMatch =
        compareResults(selectivePlans, hybridPlans) &&
        hybridStats.affectedPlans ==
        indexedStats.affectedPlans;

    if (result.sampledBenchmark)
    {
        // Compare equivalent sample workloads
        IncrementalReplanner sampleIndexedReplanner;
        IncrementalReplanner sampleHybridReplanner;

        sampleIndexedReplanner.buildIndex(
            sampleIndexedPlans
        );

        sampleHybridReplanner.buildIndex(
            sampleHybridPlans
        );

        ReplanningStatistics sampleIndexedStats =
            sampleIndexedReplanner.replanIndexedRoutes(
                benchmarkGalaxy,
                sampleIndexedPlans,
                event
            );

        ReplanningStatistics sampleHybridStats =
            sampleHybridReplanner.replanIndexedRoutes(
                benchmarkGalaxy,
                sampleHybridPlans,
                event,
                &advancedPlanner
            );

        result.sampleIndexedTime =
            sampleIndexedStats.executionTime;

        result.sampleHybridTime =
            sampleHybridStats.executionTime;

        // Extract matching samples from full dataset results
        vector<RoutePlan> selectiveSample(
            selectivePlans.begin(),
            selectivePlans.begin() +
            result.fullBenchmarkPlans
        );

        vector<RoutePlan> indexedSample(
            indexedPlans.begin(),
            indexedPlans.begin() +
            result.fullBenchmarkPlans
        );

        vector<RoutePlan> hybridSample(
            hybridPlans.begin(),
            hybridPlans.begin() +
            result.fullBenchmarkPlans
        );

        result.resultsMatch =
            result.resultsMatch &&
            compareResults(fullPlans, selectiveSample) &&
            compareResults(fullPlans, indexedSample) &&
            compareResults(fullPlans, sampleIndexedPlans);

        result.hybridResultsMatch =
            result.hybridResultsMatch &&
            compareResults(fullPlans, hybridSample) &&
            compareResults(fullPlans, sampleHybridPlans);

        // Calculate speedup using equal workloads only
        if (result.sampleIndexedTime > 0)
        {
            result.speedupVsFull =
                result.fullReplanningTime /
                result.sampleIndexedTime;
        }

        if (result.sampleHybridTime > 0)
        {
            result.hybridSpeedupVsFull =
                result.fullReplanningTime /
                result.sampleHybridTime;
        }
    }
    else
    {
        // Validate every plan against the full baseline
        result.resultsMatch =
            result.resultsMatch &&
            compareResults(fullPlans, selectivePlans) &&
            compareResults(fullPlans, indexedPlans);

        result.hybridResultsMatch =
            result.hybridResultsMatch &&
            compareResults(fullPlans, hybridPlans);

        if (result.indexedReplanningTime > 0)
        {
            result.speedupVsFull =
                result.fullReplanningTime /
                result.indexedReplanningTime;
        }

        if (result.hybridReplanningTime > 0)
        {
            result.hybridSpeedupVsFull =
                result.fullReplanningTime /
                result.hybridReplanningTime;
        }
    }

    // Compare optimized strategies on the entire dataset
    if (result.indexedReplanningTime > 0)
    {
        result.speedupVsSelective =
            result.selectiveReplanningTime /
            result.indexedReplanningTime;
    }

    if (result.hybridReplanningTime > 0)
    {
        result.hybridSpeedupVsIndexed =
            result.indexedReplanningTime /
            result.hybridReplanningTime;
    }

    return result;
}

// Verify equivalent optimal costs
bool PerformanceBenchmark::compareResults(
    const vector<RoutePlan>& first,
    const vector<RoutePlan>& second)
{
    if (first.size() != second.size())
        return false;

    for (size_t i = 0; i < first.size(); i++)
    {
        const PathResult& a = first[i].result;
        const PathResult& b = second[i].result;

        if (a.found != b.found)
            return false;

        if (!a.found)
            continue;

        if (!isfinite(a.totalCost) ||
            !isfinite(b.totalCost))
        {
            return false;
        }

        double tolerance =
            1e-9 * (1.0 + fabs(a.totalCost));

        if (fabs(a.totalCost - b.totalCost) > tolerance)
        {
            return false;
        }
    }

    return true;
}

// Display performance statistics
void PerformanceBenchmark::displayResults(
    const BenchmarkResult& result)
{
    cout << "\n===== PERFORMANCE BENCHMARK =====\n";

    cout << fixed << setprecision(6);

    cout << "Total plans: "
        << result.totalPlans << endl;

    cout << "Affected plans: "
        << result.affectedPlans << endl;

    cout << "Full baseline plans: "
        << result.fullBenchmarkPlans << endl;

    cout << "Benchmark mode: "
        << (result.sampledBenchmark
            ? "SAMPLED BASELINE"
            : "FULL BASELINE")
        << endl;

    cout << "\nFull replanning (baseline): "
        << result.fullReplanningTime << " ms" << endl;

    if (result.sampledBenchmark)
    {
        cout << "Sample indexed replanning: "
            << result.sampleIndexedTime << " ms" << endl;

        cout << "Sample hybrid replanning: "
            << result.sampleHybridTime << " ms" << endl;
    }

    cout << "\n===== ENTIRE DATASET =====\n";

    cout << "Selective replanning: "
        << result.selectiveReplanningTime << " ms" << endl;

    cout << "Indexed replanning: "
        << result.indexedReplanningTime << " ms" << endl;

    cout << "Hybrid replanning: "
        << result.hybridReplanningTime << " ms" << endl;

    cout << "\nIndex construction: "
        << result.indexBuildTime << " ms" << endl;

    cout << "Reverse graph construction: "
        << result.reverseGraphBuildTime << " ms" << endl;

    cout << "Indexed total with construction: "
        << result.indexBuildTime +
        result.indexedReplanningTime
        << " ms" << endl;

    cout << "Hybrid total with construction: "
        << result.indexBuildTime +
        result.reverseGraphBuildTime +
        result.hybridReplanningTime
        << " ms" << endl;

    cout << "\n===== SPEEDUP COMPARISON =====\n";

    cout << "Speedup vs Full"
        << (result.sampledBenchmark ? " (sample): " : ": ")
        << result.speedupVsFull << "x" << endl;

    cout << "Hybrid speedup vs Full"
        << (result.sampledBenchmark ? " (sample): " : ": ")
        << result.hybridSpeedupVsFull << "x" << endl;

    cout << "Speedup vs Selective (entire dataset): "
        << result.speedupVsSelective << "x" << endl;

    cout << "Hybrid speedup vs Indexed (entire dataset): "
        << result.hybridSpeedupVsIndexed << "x" << endl;

    cout << "\nResults match: "
        << (result.resultsMatch ? "YES" : "NO")
        << endl;

    cout << "Hybrid results match: "
        << (result.hybridResultsMatch ? "YES" : "NO")
        << endl;

    if (result.sampledBenchmark)
    {
        cout << "\nNote: Full Dijkstra validation uses "
            << result.fullBenchmarkPlans
            << " sampled plans." << endl;

        cout << "Optimized strategies are compared on "
            << result.totalPlans
            << " plans." << endl;
    }

    cout << defaultfloat << setprecision(6);
}