#pragma once

#include <string>

enum class FacilityType
{
    EnergyPlant,
    Farm,
    Hospital,
    Factory,
    DefenseSystem,
    ResearchStation,
    Spaceport,
    MiningFacility
};

struct Facility
{
    int id = 0;
    std::string name;

    FacilityType type = FacilityType::Farm;

    int constructionCost = 0;

    double resourceImpact = 0;
    double populationImpact = 0;
    double energyImpact = 0;
    double strategicValue = 0;

    double constructionTime = 0;
};
