#include "RoutePlannerTests.h"
#include "AdvancedRoutePlanner.h"
#include "RoutePlanner.h"

#include <iostream>
#include <cmath>
#include <string>
#include <vector>
#include <limits>

using namespace std;

namespace
{
    // Create a small galaxy for controlled testing
    Galaxy createTestGalaxy(int planetCount)
    {
        Galaxy galaxy;

        for (int i = 0; i < planetCount; i++)
        {
            Planet planet;

            planet.id = i;
            planet.name = "TestPlanet_" + to_string(i);

            galaxy.addPlanet(planet);
        }

        return galaxy;
    }

    // Add a directed route with a known distance
    void addTestRoute(
        Galaxy& galaxy,
        int id,
        int from,
        int to,
        double distance)
    {
        Route route;

        route.id = id;
        route.from = from;
        route.to = to;

        route.distance = distance;
        route.reliability = 1.0;
        route.available = true;

        galaxy.addRoute(route);
    }

    // Use distance as the only optimization criterion
    RouteWeights distanceWeights()
    {
        RouteWeights weights;

        weights.distance = 1.0;
        weights.fuel = 0.0;
        weights.time = 0.0;
        weights.risk = 0.0;
        weights.reliability = 0.0;

        return weights;
    }

    // Execute the advanced search algorithm
    PathResult findRoute(
        const Galaxy& galaxy,
        int source,
        int destination,
        const RouteWeights& weights)
    {
        AdvancedRoutePlanner planner;

        planner.buildReverseGraph(galaxy);

        return planner.findBidirectionalRoute(
            galaxy,
            source,
            destination,
            weights
        );
    }

    // Compare floating-point costs
    bool equalCost(double first, double second)
    {
        return isfinite(first) &&
            isfinite(second) &&
            fabs(first - second) <=
            1e-9 * (1.0 + fabs(first));
    }
}

// Test 1: Source and destination are identical
bool RoutePlannerTests::testSamePlanet()
{
    Galaxy galaxy = createTestGalaxy(2);

    PathResult result = findRoute(
        galaxy, 0, 0, distanceWeights()
    );

    return result.found &&
        equalCost(result.totalCost, 0.0) &&
        result.path == vector<int>{0}&&
        result.routeIds.empty();
}

// Test 2: Destination cannot be reached
bool RoutePlannerTests::testUnreachableDestination()
{
    Galaxy galaxy = createTestGalaxy(3);

    addTestRoute(galaxy, 0, 0, 1, 10);

    PathResult result = findRoute(
        galaxy, 0, 2, distanceWeights()
    );

    return !result.found &&
        result.path.empty() &&
        result.routeIds.empty();
}

// Test 3: Respect directed route orientation
bool RoutePlannerTests::testDirectedRoutes()
{
    Galaxy galaxy = createTestGalaxy(2);

    addTestRoute(galaxy, 0, 0, 1, 10);

    PathResult forward = findRoute(
        galaxy, 0, 1, distanceWeights()
    );

    PathResult backward = findRoute(
        galaxy, 1, 0, distanceWeights()
    );

    return forward.found &&
        equalCost(forward.totalCost, 10.0) &&
        !backward.found;
}

// Test 4: Block a route after building the reverse index
bool RoutePlannerTests::testBlockedRoute()
{
    Galaxy galaxy = createTestGalaxy(3);

    addTestRoute(galaxy, 0, 0, 1, 5);
    addTestRoute(galaxy, 1, 1, 2, 5);
    addTestRoute(galaxy, 2, 0, 2, 30);

    AdvancedRoutePlanner planner;

    planner.buildReverseGraph(galaxy);

    PathResult before =
        planner.findBidirectionalRoute(
            galaxy, 0, 2, distanceWeights()
        );

    if (!galaxy.setRouteAvailability(1, false))
        return false;

    PathResult after =
        planner.findBidirectionalRoute(
            galaxy, 0, 2, distanceWeights()
        );

    return before.found &&
        equalCost(before.totalCost, 10.0) &&
        after.found &&
        equalCost(after.totalCost, 30.0) &&
        after.routeIds == vector<int>{2};
}

// Test 5: Reject invalid planet identifiers
bool RoutePlannerTests::testInvalidEndpoints()
{
    Galaxy galaxy = createTestGalaxy(2);

    PathResult first = findRoute(
        galaxy, -1, 1, distanceWeights()
    );

    PathResult second = findRoute(
        galaxy, 0, 5, distanceWeights()
    );

    return !first.found && !second.found;
}

// Test 6: Reject invalid optimization weights
bool RoutePlannerTests::testInvalidWeights()
{
    Galaxy galaxy = createTestGalaxy(2);

    addTestRoute(galaxy, 0, 0, 1, 10);

    RouteWeights weights = distanceWeights();

    weights.distance = -1.0;

    PathResult negative = findRoute(
        galaxy, 0, 1, weights
    );

    weights.distance =
        numeric_limits<double>::infinity();

    PathResult infinite = findRoute(
        galaxy, 0, 1, weights
    );

    weights.distance =
        numeric_limits<double>::quiet_NaN();

    PathResult invalid = findRoute(
        galaxy, 0, 1, weights
    );

    return !negative.found &&
        !infinite.found &&
        !invalid.found;
}

// Test 7: Handle zero-cost routes and cycles
bool RoutePlannerTests::testZeroCostRoutes()
{
    Galaxy galaxy = createTestGalaxy(3);

    addTestRoute(galaxy, 0, 0, 1, 0);
    addTestRoute(galaxy, 1, 1, 2, 0);
    addTestRoute(galaxy, 2, 1, 0, 0);

    PathResult result = findRoute(
        galaxy, 0, 2, distanceWeights()
    );

    return result.found &&
        equalCost(result.totalCost, 0.0) &&
        result.path == vector<int>{0, 1, 2};
}

// Test 8: Accept different equally optimal paths
bool RoutePlannerTests::testMultipleOptimalPaths()
{
    Galaxy galaxy = createTestGalaxy(4);

    addTestRoute(galaxy, 0, 0, 1, 5);
    addTestRoute(galaxy, 1, 1, 3, 5);

    addTestRoute(galaxy, 2, 0, 2, 5);
    addTestRoute(galaxy, 3, 2, 3, 5);

    PathResult result = findRoute(
        galaxy, 0, 3, distanceWeights()
    );

    bool validPath =
        (result.path == vector<int>{0, 1, 3}&&
            result.routeIds == vector<int>{0, 1}) ||
        (result.path == vector<int>{0, 2, 3}&&
            result.routeIds == vector<int>{2, 3});

    return result.found &&
        equalCost(result.totalCost, 10.0) &&
        validPath;
}

// Test 9: Verify multi-objective optimization
bool RoutePlannerTests::testMultiObjectiveCost()
{
    Galaxy galaxy = createTestGalaxy(3);

    Route direct;

    direct.id = 0;
    direct.from = 0;
    direct.to = 2;

    direct.distance = 10;
    direct.fuelCost = 100;
    direct.travelTime = 2;
    direct.risk = 0.9;
    direct.reliability = 0.80;

    galaxy.addRoute(direct);

    Route alternative;

    alternative.id = 1;
    alternative.from = 0;
    alternative.to = 1;

    alternative.distance = 8;
    alternative.fuelCost = 5;
    alternative.travelTime = 3;
    alternative.risk = 0.1;
    alternative.reliability = 0.99;

    galaxy.addRoute(alternative);

    alternative.id = 2;
    alternative.from = 1;
    alternative.to = 2;

    galaxy.addRoute(alternative);

    RouteWeights weights;

    PathResult standard =
        RoutePlanner::findOptimalRoute(
            galaxy, 0, 2, weights
        );

    PathResult advanced = findRoute(
        galaxy, 0, 2, weights
    );

    double expectedCost =
        2.0 * (8.0 + 5.0 + 3.0 + 0.1 -
            log(0.99));

    return standard.found &&
        advanced.found &&
        equalCost(standard.totalCost,
            advanced.totalCost) &&
        equalCost(advanced.totalCost,
            expectedCost) &&
        advanced.path == vector<int>{0, 1, 2}&&
        equalCost(advanced.totalDistance, 16.0) &&
        equalCost(advanced.totalFuel, 10.0) &&
        equalCost(advanced.totalTime, 6.0) &&
        equalCost(advanced.totalRisk, 0.2) &&
        equalCost(advanced.totalReliability, 0.9801);
}

// Test 10: Verify complete path reconstruction
bool RoutePlannerTests::testPathReconstruction()
{
    Galaxy galaxy = createTestGalaxy(5);

    addTestRoute(galaxy, 0, 0, 1, 5);
    addTestRoute(galaxy, 1, 1, 2, 10);
    addTestRoute(galaxy, 2, 2, 3, 15);
    addTestRoute(galaxy, 3, 3, 4, 20);

    addTestRoute(galaxy, 4, 0, 4, 100);

    PathResult result = findRoute(
        galaxy, 0, 4, distanceWeights()
    );

    return result.found &&
        equalCost(result.totalCost, 50.0) &&
        equalCost(result.totalDistance, 50.0) &&
        result.path == vector<int>{0, 1, 2, 3, 4}&&
        result.routeIds == vector<int>{0, 1, 2, 3};
}

// Execute all correctness tests
bool RoutePlannerTests::runAllTests()
{
    cout << "\n===== ROUTE PLANNER UNIT TESTS =====\n";

    int passed = 0;
    int total = 0;

    auto runTest = [&](const string& name, bool result)
        {
            total++;

            if (result)
                passed++;

            cout << name << ": "
                << (result ? "PASSED" : "FAILED")
                << endl;
        };

    runTest("Same planet",
        testSamePlanet());

    runTest("Unreachable destination",
        testUnreachableDestination());

    runTest("Directed routes",
        testDirectedRoutes());

    runTest("Blocked route",
        testBlockedRoute());

    runTest("Invalid endpoints",
        testInvalidEndpoints());

    runTest("Invalid weights",
        testInvalidWeights());

    runTest("Zero-cost routes",
        testZeroCostRoutes());

    runTest("Multiple optimal paths",
        testMultipleOptimalPaths());

    runTest("Multi-objective cost",
        testMultiObjectiveCost());

    runTest("Path reconstruction",
        testPathReconstruction());

    cout << "\nPassed tests: "
        << passed << "/" << total << endl;

    cout << "Failed tests: "
        << total - passed << endl;

    cout << "Overall validation: "
        << (passed == total ? "PASSED" : "FAILED")
        << endl;

    return passed == total;
}