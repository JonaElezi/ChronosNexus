#pragma once

#include <chrono>
#include <cstddef>

// Available route planning strategies
enum class OptimizationStrategy {
    StandardDijkstra,
    BidirectionalDijkstra
};

// Computational limits for the optimization process
struct ComputationalBudget {
    double maxExecutionTimeMs = 5000.0;
    std::size_t maxExploredNodes = 1000000;
    std::size_t maxMemoryBytes = 512ULL * 1024 * 1024;
};

// Statistics collected during optimization
struct OptimizationStatistics {
    std::size_t processedRequests = 0;
    std::size_t exploredNodes = 0;

    double executionTimeMs = 0.0;

    bool budgetExceeded = false;

    OptimizationStrategy selectedStrategy =
        OptimizationStrategy::StandardDijkstra;
};

class MetaOptimizer {
private:
    ComputationalBudget budget;
    OptimizationStatistics statistics;

    std::chrono::steady_clock::time_point startTime;
    mutable std::chrono::steady_clock::time_point lastMemoryCheck;
    mutable std::size_t cachedPeakMemory = 0;
    bool isMemoryAvailable() const;

public:
    explicit MetaOptimizer(
        const ComputationalBudget& budget
    );

    void reset();

    // Peak resident memory of the entire process, in bytes.
    static std::size_t getPeakMemoryBytes();

    OptimizationStrategy selectStrategy(
        int planetCount,
        int routeCount
    );

    bool isBudgetAvailable() const;

    bool tryExploreNode();

    bool isTimeAvailable() const;

    void markBudgetExceeded();

    void recordSearch(std::size_t exploredNodes);

    double getElapsedTimeMs() const;

    OptimizationStatistics getStatistics() const;

    void displayStatistics() const;
};
