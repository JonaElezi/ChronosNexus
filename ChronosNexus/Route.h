#pragma once

struct Route
{
    int id = 0;
    int from = 0;
    int to = 0;

    double distance = 0;
    double travelTime = 0;
    double fuelCost = 0;
    double risk = 0;
    double capacity = 0;
    double reliability = 1;

    bool available = true;
    bool isWormhole = false;
};
