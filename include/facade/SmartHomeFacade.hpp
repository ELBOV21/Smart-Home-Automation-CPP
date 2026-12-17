#pragma once

#include "core/SmartHomeHub.hpp"

#include <memory>
#include <string>

namespace smarthome {

// Facade Pattern: Simplified high-level interface hiding internal subsystem complexities
class SmartHomeFacade {
public:
    SmartHomeFacade();

    // Populates the home with EcoBrand, ProBrand, LegacyAdapter devices, groups, and observers
    void setupDefaultHome();

    // High-level routines
    void activateMorningRoutine();
    void activateNightMode();
    void leaveHome();
    void arriveHome();

    // Automation Strategy switching
    void setEnergySavingMode();
    void setComfortMode();

    // Command-driven device/group actions (all undoable)
    bool turnOnComponent(const std::string& name);
    bool turnOffComponent(const std::string& name);
    bool queueTurnOnComponent(const std::string& name);
    bool queueTurnOffComponent(const std::string& name);
    void processQueuedCommands();
    bool undoLastCommand();

    bool dimLight(const std::string& lightName, int brightness);
    bool setThermostatTarget(const std::string& thermostatName, double targetTemp);

    // Event & simulation triggers
    bool simulateMotionDetected(const std::string& sensorName);
    bool simulateTemperatureDrop(const std::string& thermostatName, double ambientTemp);
    bool simulateUnexpectedDoorUnlock(const std::string& lockName);
    void simulateRoomOccupancy(const std::string& roomName, bool occupied);

    void armSecurity();
    void disarmSecurity();
    void setNightTime(bool isNight);

    void printSystemOverview() const;
    void printGroupHierarchy(const std::string& groupName) const;

private:
    SmartHomeHub& hub_;
};

} // namespace smarthome
