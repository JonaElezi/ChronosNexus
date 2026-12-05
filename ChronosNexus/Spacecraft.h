#pragma once
#include <string>

struct Spacecraft
{
    int id = 0;
    std::string name;

    int currentLocation = 0;

    double cargoCapacity = 0;
    double fuelCapacity = 0;
    double currentFuel = 0;

    double speed = 1;
    double reliability = 1;
    double operatingCost = 0;

    double availableTime = 0;

    bool available = true;
};
