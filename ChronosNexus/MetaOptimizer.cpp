#include "MetaOptimizer.h"
#include <iostream>
#include <iomanip>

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
        && statistics.exploredNodes < budget.maxExploredNodes;
}
// Record a finished or interrupted search
void MetaOptimizer::recordSearch(size_t exploredNodes) {
    statistics.processedRequests++;
    statistics.exploredNodes += exploredNodes;
    statistics.executionTimeMs = getElapsedTimeMs();

    statistics.budgetExceeded =
        statistics.budgetExceeded ||
        statistics.executionTimeMs > budget.maxExecutionTimeMs ||
        statistics.exploredNodes > budget.maxExploredNodes;
}

// Return current optimization statistics
OptimizationStatistics MetaOptimizer::getStatistics() const {
    OptimizationStatistics result = statistics;

    result.executionTimeMs = getElapsedTimeMs();

    result.budgetExceeded =
        result.budgetExceeded ||
        result.executionTimeMs > budget.maxExecutionTimeMs ||
        result.exploredNodes > budget.maxExploredNodes;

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
    return getElapsedTimeMs() < budget.maxExecutionTimeMs;
}

// Mark a search as interrupted by the computational budget
void MetaOptimizer::markBudgetExceeded() {
    statistics.budgetExceeded = true;
}