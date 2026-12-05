#pragma once

#include <string>
#include "Resource.h"

struct Mission
{
    int id = 0;
    std::string name;

    int origin = 0;
    int destination = 0;

    ResourceType cargoType = ResourceType::Food;

    double cargoAmount = 0;
    double deadline = 0;

    int priority = 0;
    double importance = 1;

    double minimumReliability = 0;
    double minimumSpeed = 0;
};
