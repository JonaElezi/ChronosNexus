#pragma once

class RoutePlannerTests
{
public:

    // Execute all route planner correctness tests
    static bool runAllTests();

private:

    static bool testSamePlanet();

    static bool testUnreachableDestination();

    static bool testDirectedRoutes();

    static bool testBlockedRoute();

    static bool testInvalidEndpoints();

    static bool testInvalidWeights();

    static bool testZeroCostRoutes();

    static bool testMultipleOptimalPaths();

    static bool testMultiObjectiveCost();

    static bool testPathReconstruction();
};
