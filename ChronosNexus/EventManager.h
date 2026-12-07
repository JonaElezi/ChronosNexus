#pragma once

#include <vector>
#include "DynamicEvent.h"
#include "Galaxy.h"
#include "Spacecraft.h"
#include "Mission.h"

class EventManager
{
private:
    std::vector<DynamicEvent> events;
    int processedEvents = 0;

public:
    void addEvent(const DynamicEvent& event);

    void processEvents(Galaxy& galaxy, double currentTime);

    bool applyEvent(Galaxy& galaxy, const DynamicEvent& event);

    // Apply events affecting spacecraft and missions
    bool applyEvent(
        Galaxy& galaxy,
        const DynamicEvent& event,
        std::vector<Spacecraft>& spacecrafts,
        std::vector<Mission>& missions
    );

    // Process events affecting the entire civilization
    void processEvents(
        Galaxy& galaxy,
        std::vector<Spacecraft>& spacecrafts,
        std::vector<Mission>& missions,
        double currentTime
    );

    const std::vector<DynamicEvent>& getEvents() const;

    int getProcessedEvents() const;

    void printEvents() const;
};
