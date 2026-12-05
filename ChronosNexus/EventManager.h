#pragma once

#include <vector>
#include "DynamicEvent.h"
#include "Galaxy.h"

class EventManager
{
private:
    std::vector<DynamicEvent> events;
    int processedEvents = 0;

public:
    void addEvent(const DynamicEvent& event);

    void processEvents(Galaxy& galaxy, double currentTime);

    bool applyEvent(Galaxy& galaxy, const DynamicEvent& event);

    const std::vector<DynamicEvent>& getEvents() const;

    int getProcessedEvents() const;

    void printEvents() const;
};
