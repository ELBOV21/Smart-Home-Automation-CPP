#pragma once

#include <string>

namespace smarthome {

class SmartHomeHub;

// Strategy Pattern: Interchangeable runtime automation modes
class IAutomationStrategy {
public:
    virtual ~IAutomationStrategy() = default;

    virtual std::string getName() const = 0;
    virtual void applyToHome(SmartHomeHub& hub) = 0;
    virtual void handleRoomOccupancy(SmartHomeHub& hub, const std::string& room, bool occupied) = 0;
};

// Energy Saving Mode: dims/turns off lights in unoccupied rooms, sets eco temperature
class EnergySavingStrategy : public IAutomationStrategy {
public:
    std::string getName() const override { return "Energy Saving Mode"; }
    void applyToHome(SmartHomeHub& hub) override;
    void handleRoomOccupancy(SmartHomeHub& hub, const std::string& room, bool occupied) override;
};

// Comfort Mode: maintains preset comfortable brightness and temperature preferences
class ComfortStrategy : public IAutomationStrategy {
public:
    std::string getName() const override { return "Comfort Mode"; }
    void applyToHome(SmartHomeHub& hub) override;
    void handleRoomOccupancy(SmartHomeHub& hub, const std::string& room, bool occupied) override;
};

} // namespace smarthome
