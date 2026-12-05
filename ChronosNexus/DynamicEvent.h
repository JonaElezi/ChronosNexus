#pragma once

#include <string>
#include "Resource.h"

enum class EventType
{
    WormholeCollapse,
    RouteBlocked,
    PirateAttack,
    SpacecraftDestroyed,
    EmergencyResourceRequest,
    ResourceProductionDecrease,
    NewColonyDiscovered,
    PopulationIncrease,
    ResourceUnavailable,
    NewHighPriorityMission,
    RouteRiskIncrease,
    SpacecraftFailure
};

struct DynamicEvent
{
    int id = 0;

    EventType type = EventType::RouteBlocked;

    double eventTime = 0;
    double severity = 0;

    int sourcePlanet = -1;
    int destinationPlanet = -1;
    int routeId = -1;

    int planetId = -1;
    int spacecraftId = -1;
    int missionId = -1;

    ResourceType resourceType = ResourceType::Food;

    double value = 0;

    std::string description;
};
