#pragma once

#include <vector>
#include "Galaxy.h"
#include "IncrementalReplanner.h"

// Configuration for reproducible dataset generation
struct DatasetConfig
{
    int planetCount = 100;
    int routeCount = 500;
    int planCount = 50;

    unsigned int seed = 42;
};

// Supported dataset sizes
enum class DatasetSize
{
    Small,
    Medium,
    Large,
    Extreme
};

class DatasetGenerator
{
public:

    // Return configuration for a predefined dataset size
    static DatasetConfig getConfiguration(
        DatasetSize size
    );

    // Generate a synthetic galaxy
    static Galaxy generateGalaxy(
        const DatasetConfig& config
    );

    // Generate initial route plans
    static std::vector<RoutePlan> generateRoutePlans(
        const Galaxy& galaxy,
        const DatasetConfig& config
    );
};
