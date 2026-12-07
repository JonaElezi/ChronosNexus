#pragma once
#include <string>
#include <vector>
#include "Resource.h"

// All location types share the same graph vertex and resource model.
enum class LocationType { Planet, Colony, SpaceStation };

struct Planet
{
    int id = 0;
    std::string name;

    long long population = 0;

    double x = 0;
    double y = 0;
    double z = 0;

    double technologyLevel = 0;
    double defenseLevel = 0;
    double strategicImportance = 0;

    std::vector<Resource> resources;
    LocationType locationType = LocationType::Planet;
};
