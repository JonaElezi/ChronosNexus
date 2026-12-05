#include "PerformanceBenchmark.h"
#include "EventManager.h"
#include "AdvancedRoutePlanner.h"

#include <iostream>
#include <chrono>
#include <cmath>
#include <iomanip>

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

    // Create an independent galaxy for benchmarking
    Galaxy benchmarkGalaxy = galaxy;

    EventManager eventManager;

    // Apply the dynamic event
    if (!eventManager.applyEvent(benchmarkGalaxy, event))
    {
        cout << "Benchmark failed: Invalid event." << endl;
        return result;
    }

    // Identical initial plans for a fair comparison
    vector<RoutePlan> fullPlans = initialPlans;
    vector<RoutePlan> selectivePlans = initialPlans;
    vector<RoutePlan> indexedPlans = initialPlans;
    vector<RoutePlan> hybridPlans = initialPlans;

    IncrementalReplanner indexedReplanner;

    // Measure route index construction
    auto indexStart = chrono::steady_clock::now();

    indexedReplanner.buildIndex(indexedPlans);

    auto indexEnd = chrono::steady_clock::now();

    result.indexBuildTime =
        chrono::duration<double, milli>(
            indexEnd - indexStart).count();

    // Copy the initial index for the hybrid strategy
    IncrementalReplanner hybridReplanner =
        indexedReplanner;

    AdvancedRoutePlanner advancedPlanner;

    // Construct the reverse graph once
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
            reverseEnd - reverseStart).count();

    // Strategy 1: Full replanning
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
            fullEnd - fullStart).count();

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

    // Verify correctness against full replanning
    result.resultsMatch =
        compareResults(fullPlans, selectivePlans) &&
        compareResults(fullPlans, indexedPlans);

    result.hybridResultsMatch =
        compareResults(fullPlans, hybridPlans) &&
        hybridStats.affectedPlans ==
        indexedStats.affectedPlans;

    // Calculate indexed speedup ratios
    if (result.indexedReplanningTime > 0)
    {
        result.speedupVsFull =
            result.fullReplanningTime /
            result.indexedReplanningTime;

        result.speedupVsSelective =
            result.selectiveReplanningTime /
            result.indexedReplanningTime;
    }

    // Calculate hybrid speedup ratios
    if (result.hybridReplanningTime > 0)
    {
        result.hybridSpeedupVsFull =
            result.fullReplanningTime /
            result.hybridReplanningTime;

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

        // Both algorithms found no available route
        if (!a.found)
            continue;

        if (!isfinite(a.totalCost) ||
            !isfinite(b.totalCost))
        {
            return false;
        }

        // Floating-point tolerance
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

    cout << "\nFull replanning: "
        << result.fullReplanningTime << " ms" << endl;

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

    cout << "\nSpeedup vs Full: "
        << result.speedupVsFull << "x" << endl;

    cout << "Speedup vs Selective: "
        << result.speedupVsSelective << "x" << endl;

    cout << "\nHybrid speedup vs Full: "
        << result.hybridSpeedupVsFull << "x" << endl;

    cout << "Hybrid speedup vs Indexed: "
        << result.hybridSpeedupVsIndexed << "x" << endl;

    cout << "\nResults match: "
        << (result.resultsMatch ? "YES" : "NO")
        << endl;

    cout << "Hybrid results match: "
        << (result.hybridResultsMatch ? "YES" : "NO")
        << endl;

    cout << defaultfloat << setprecision(6);
}