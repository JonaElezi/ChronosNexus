#include "EventManager.h"
#include <iostream>
#include <algorithm>
#include <cmath>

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

    // Handle pirate attacks and increased route risk
    case EventType::PirateAttack:
    case EventType::RouteRiskIncrease:
    {
        bool success = galaxy.increaseRouteRisk(
            event.routeId,
            event.value
        );

        if (success)
        {
            cout << "\nRoute risk increased successfully!"
                << endl;

            cout << "Route ID: "
                << event.routeId << endl;
        }

        return success;
    }

    // Handle resource production disruptions
    case EventType::ResourceProductionDecrease:
    {
        bool success = galaxy.decreaseResourceProduction(
            event.planetId,
            event.resourceType,
            event.value
        );

        if (success)
        {
            cout << "\nResource production decreased!"
                << endl;

            cout << "Planet ID: "
                << event.planetId << endl;
        }

        return success;
    }

    // Handle population growth
    case EventType::PopulationIncrease:
    {
        bool success = galaxy.increasePopulation(
            event.planetId,
            event.value
        );

        if (success)
        {
            cout << "\nPopulation increased!"
                << endl;

            cout << "Planet ID: "
                << event.planetId << endl;
        }

        return success;
    }

    // Handle unavailable resources
    case EventType::ResourceUnavailable:
    {
        bool success = galaxy.setResourceUnavailable(
            event.planetId,
            event.resourceType
        );

        if (success)
        {
            cout << "\nResource is now unavailable!"
                << endl;

            cout << "Planet ID: "
                << event.planetId << endl;
        }

        return success;
    }

    default:
        // Handle the discovery of a new colony
    case EventType::NewColonyDiscovered:
    {
        // Assign the next valid planet ID
        int newPlanetId = galaxy.getPlanetCount();

        if (event.planetId != -1 &&
            event.planetId != newPlanetId)
        {
            return false;
        }

        Planet colony;

        colony.id = newPlanetId;
        colony.locationType = LocationType::Colony;
        colony.name = "Colony_" + to_string(newPlanetId);

        // Initialize the newly discovered colony
        colony.population = 0;
        colony.technologyLevel = 0;
        colony.defenseLevel = 0;
        colony.strategicImportance = 1.0;

        // Add the colony to the galaxy
        galaxy.addPlanet(colony);

        if (galaxy.getPlanetCount() != newPlanetId + 1)
        {
            return false;
        }

        cout << "\nNew colony discovered successfully!\n";

        cout << "Colony ID: "
            << colony.id << "\n";

        cout << "Colony name: "
            << colony.name << "\n";

        cout << "Total planets: "
            << galaxy.getPlanetCount() << "\n";

        return true;
    }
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
// Apply dynamic events affecting spacecraft and missions
bool EventManager::applyEvent(
    Galaxy& galaxy,
    const DynamicEvent& event,
    vector<Spacecraft>& spacecrafts,
    vector<Mission>& missions)
{
    switch (event.type)
    {
    case EventType::SpacecraftDestroyed:
    case EventType::SpacecraftFailure:
    {
        for (Spacecraft& ship : spacecrafts)
        {
            if (ship.id == event.spacecraftId)
            {
                ship.available = false;

                if (event.type ==
                    EventType::SpacecraftDestroyed)
                {
                    ship.reliability = 0.0;
                    ship.currentFuel = 0.0;
                }

                cout << "\nSpacecraft is unavailable!\n";
                cout << "Spacecraft ID: "
                    << ship.id << "\n";

                return true;
            }
        }

        return false;
    }

        // Handle emergency resource requests and urgent missions
    case EventType::EmergencyResourceRequest:
    case EventType::NewHighPriorityMission:
    {
        // Validate mission data
        int planetCount = galaxy.getPlanetCount();

        if (event.sourcePlanet < 0 ||
            event.sourcePlanet >= planetCount ||
            event.destinationPlanet < 0 ||
            event.destinationPlanet >= planetCount ||
            event.sourcePlanet == event.destinationPlanet ||
            event.missionId < 0 ||
            !isfinite(event.value) ||
            event.value <= 0)
        {
            return false;
        }

        // Prevent duplicate mission IDs
        for (const Mission& existingMission : missions)
        {
            if (existingMission.id == event.missionId)
            {
                return false;
            }
        }

        Mission mission;

        mission.id = event.missionId;
        mission.origin = event.sourcePlanet;
        mission.destination = event.destinationPlanet;

        mission.cargoType = event.resourceType;
        mission.cargoAmount = event.value;

        mission.minimumReliability = 0.8;
        mission.importance = 10.0;

        if (event.type ==
            EventType::EmergencyResourceRequest)
        {
            mission.name = "Emergency Resource Delivery";
            mission.priority = 100;
            mission.deadline = event.eventTime + 24.0;
        }
        else
        {
            mission.name = "High Priority Mission";
            mission.priority = 90;
            mission.deadline = event.eventTime + 48.0;
        }

        missions.push_back(mission);

        cout << "\nUrgent mission created successfully!\n";

        cout << "Mission ID: "
            << mission.id << "\n";

        cout << "Mission name: "
            << mission.name << "\n";

        cout << "Priority: "
            << mission.priority << "\n";

        cout << "Cargo amount: "
            << mission.cargoAmount << "\n";

        return true;
    }

    default:
        return applyEvent(galaxy, event);
    }
}

// Process events affecting the civilization
void EventManager::processEvents(
    Galaxy& galaxy,
    vector<Spacecraft>& spacecrafts,
    vector<Mission>& missions,
    double currentTime)
{
    auto it = events.begin();

    while (it != events.end())
    {
        if (it->eventTime > currentTime)
            break;

        if (applyEvent(
            galaxy,
            *it,
            spacecrafts,
            missions))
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