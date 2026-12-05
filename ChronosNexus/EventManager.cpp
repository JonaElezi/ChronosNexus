#include "EventManager.h"
#include <iostream>
#include <algorithm>

using namespace std;

// Add a new dynamic event
void EventManager::addEvent(const DynamicEvent& event)
{
    events.push_back(event);

    stable_sort(events.begin(), events.end(),
        [](const DynamicEvent& a, const DynamicEvent& b)
        {
            return a.eventTime < b.eventTime;
        });
}

// Process events according to simulation time
void EventManager::processEvents(
    Galaxy& galaxy, double currentTime)
{
    auto it = events.begin();

    while (it != events.end())
    {
        if (it->eventTime > currentTime)
            break;

        if (applyEvent(galaxy, *it))
        {
            processedEvents++;
            it = events.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

// Apply changes to the galaxy
bool EventManager::applyEvent(
    Galaxy& galaxy, const DynamicEvent& event)
{
    switch (event.type)
    {
    case EventType::RouteBlocked:
    case EventType::WormholeCollapse:
    {
        bool success = galaxy.setRouteAvailability(
            event.routeId, false);

        if (success)
        {
            cout << "\nEvent processed successfully!"
                << endl;

            cout << "Description: "
                << event.description << endl;

            cout << "Route ID: "
                << event.routeId << endl;

            cout << "Route is now unavailable."
                << endl;
        }
        else
        {
            cout << "Error: Route not found." << endl;
        }

        return success;
    }

    default:
        return false;
    }
}

// Return pending events
const vector<DynamicEvent>& EventManager::getEvents() const
{
    return events;
}

// Return number of processed events
int EventManager::getProcessedEvents() const
{
    return processedEvents;
}

// Display pending events
void EventManager::printEvents() const
{
    cout << "\n===== DYNAMIC EVENTS =====\n";

    for (const DynamicEvent& event : events)
    {
        cout << "\nEvent ID: " << event.id << endl;
        cout << "Time: " << event.eventTime << endl;
        cout << "Severity: " << event.severity << endl;
        cout << "Description: "
            << event.description << endl;
    }

    cout << "\nPending events: "
        << events.size() << endl;

    cout << "Processed events: "
        << processedEvents << endl;
}