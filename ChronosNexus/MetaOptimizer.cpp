#include "MetaOptimizer.h"
#include <iostream>
#include <iomanip>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#include <psapi.h>
#pragma comment(lib, "Psapi.lib")
#else
#include <sys/resource.h>
#endif

using namespace std;

// Initialize the optimizer with a computational budget
MetaOptimizer::MetaOptimizer(
    const ComputationalBudget& budget
) : budget(budget) {
    reset();
}

// Reset statistics and restart the timer
void MetaOptimizer::reset() {
    statistics = OptimizationStatistics{};
    startTime = chrono::steady_clock::now();
    lastMemoryCheck = startTime;
    cachedPeakMemory = getPeakMemoryBytes();
}

// Select an algorithm based on graph size and density
OptimizationStrategy MetaOptimizer::selectStrategy(
    int planetCount,
    int routeCount
) {
    if (planetCount >= 500 || routeCount >= 5000) {
        statistics.selectedStrategy =
            OptimizationStrategy::BidirectionalDijkstra;
    }
    else {
        statistics.selectedStrategy =
            OptimizationStrategy::StandardDijkstra;
    }

    return statistics.selectedStrategy;
}

// Calculate elapsed execution time in milliseconds
double MetaOptimizer::getElapsedTimeMs() const {
    auto currentTime = chrono::steady_clock::now();

    return chrono::duration<double, milli>(
        currentTime - startTime
    ).count();
}

// Check whether computational resources are still available
bool MetaOptimizer::isBudgetAvailable() const {
    return getElapsedTimeMs() < budget.maxExecutionTimeMs
        && statistics.exploredNodes < budget.maxExploredNodes
        && isMemoryAvailable();
}
// Record a finished or interrupted search
void MetaOptimizer::recordSearch(size_t exploredNodes) {
    statistics.processedRequests++;
    statistics.exploredNodes += exploredNodes;
    statistics.executionTimeMs = getElapsedTimeMs();

    statistics.budgetExceeded =
        statistics.budgetExceeded ||
        statistics.executionTimeMs > budget.maxExecutionTimeMs ||
        statistics.exploredNodes > budget.maxExploredNodes ||
        !isMemoryAvailable();
}

// Return current optimization statistics
OptimizationStatistics MetaOptimizer::getStatistics() const {
    OptimizationStatistics result = statistics;

    result.executionTimeMs = getElapsedTimeMs();

    result.budgetExceeded =
        result.budgetExceeded ||
        result.executionTimeMs > budget.maxExecutionTimeMs ||
        result.exploredNodes > budget.maxExploredNodes ||
        getPeakMemoryBytes() > budget.maxMemoryBytes;

    return result;
}

// Display optimization strategy and budget usage
void MetaOptimizer::displayStatistics() const {
    OptimizationStatistics result = getStatistics();

    cout << "\n===== META-OPTIMIZATION =====\n";

    cout << "Selected strategy: ";

    if (result.selectedStrategy ==
        OptimizationStrategy::BidirectionalDijkstra) {
        cout << "Bidirectional Dijkstra\n";
    }
    else {
        cout << "Standard Dijkstra\n";
    }

    cout << "Processed requests: "
        << result.processedRequests << "\n";

    cout << "Explored nodes: "
        << result.exploredNodes << "\n";

    cout << "Maximum allowed nodes: "
        << budget.maxExploredNodes << "\n";

    cout << "Execution time: "
        << result.executionTimeMs << " ms\n";

    cout << "Time budget: "
        << budget.maxExecutionTimeMs << " ms\n";

    cout << "Peak process memory (MiB): "
        << getPeakMemoryBytes() / (1024.0 * 1024.0) << "\n";
    cout << "Memory budget (MiB): "
        << budget.maxMemoryBytes / (1024.0 * 1024.0) << "\n";

    cout << "Budget exceeded: "
        << (result.budgetExceeded ? "YES" : "NO")
        << "\n";

    cout << "Budget remaining: "
        << (isBudgetAvailable() ? "YES" : "NO")
        << "\n";
}

// Check and consume one node from the computational budget
bool MetaOptimizer::tryExploreNode() {
    if (!isBudgetAvailable()) {
        markBudgetExceeded();
        return false;
    }

    statistics.exploredNodes++;
    return true;
}

// Check the time limit independently of the node limit
bool MetaOptimizer::isTimeAvailable() const {
    return getElapsedTimeMs() < budget.maxExecutionTimeMs && isMemoryAvailable();
}

// Mark a search as interrupted by the computational budget
void MetaOptimizer::markBudgetExceeded() {
    statistics.budgetExceeded = true;
}

// Query OS-reported peak resident memory; Windows and Linux use different units.
size_t MetaOptimizer::getPeakMemoryBytes() {
#ifdef _WIN32
    PROCESS_MEMORY_COUNTERS counters{};
    counters.cb = sizeof(counters);
    if (GetProcessMemoryInfo(GetCurrentProcess(), &counters, sizeof(counters)))
        return counters.PeakWorkingSetSize;
#else
    struct rusage usage{};
    if (getrusage(RUSAGE_SELF, &usage) == 0) {
#ifdef __APPLE__
        return static_cast<size_t>(usage.ru_maxrss);
#else
        return static_cast<size_t>(usage.ru_maxrss) * 1024;
#endif
    }
#endif
    return 0;
}

// Sample at most once per 2 ms to avoid an OS call on every graph edge.
bool MetaOptimizer::isMemoryAvailable() const {
    auto now = chrono::steady_clock::now();
    if (now - lastMemoryCheck >= chrono::milliseconds(2)) {
        cachedPeakMemory = getPeakMemoryBytes();
        lastMemoryCheck = now;
    }
    return cachedPeakMemory != 0 && cachedPeakMemory <= budget.maxMemoryBytes;
}
