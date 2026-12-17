#pragma once

#include "core/DeviceGroup.hpp"
#include "core/SmartComponent.hpp"
#include "core/SmartDevice.hpp"
#include "patterns/AutomationStrategy.hpp"
#include "patterns/Command.hpp"
#include "patterns/Observer.hpp"

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace smarthome {

// Singleton Pattern: Centralized controller / hub managing all devices, groups, commands, and strategies
class SmartHomeHub {
public:
    static SmartHomeHub& getInstance();

    SmartHomeHub(const SmartHomeHub&) = delete;
    SmartHomeHub& operator=(const SmartHomeHub&) = delete;
    SmartHomeHub(SmartHomeHub&&) = delete;
    SmartHomeHub& operator=(SmartHomeHub&&) = delete;

    void registerDevice(const std::shared_ptr<SmartDevice>& device);
    void registerGroup(const std::shared_ptr<DeviceGroup>& group);
    void registerObserver(const std::shared_ptr<IObserver>& observer);

    std::shared_ptr<SmartDevice> getDevice(const std::string& name) const;
    std::shared_ptr<DeviceGroup> getGroup(const std::string& name) const;
    std::shared_ptr<SmartComponent> getComponent(const std::string& name) const;

    std::vector<std::shared_ptr<SmartDevice>> getAllDevices() const;
    std::vector<std::shared_ptr<DeviceGroup>> getAllGroups() const;
    std::vector<std::shared_ptr<SmartDevice>> getDevicesInRoom(const std::string& room) const;

    void setAutomationStrategy(std::shared_ptr<IAutomationStrategy> strategy);
    std::shared_ptr<IAutomationStrategy> getAutomationStrategy() const { return strategy_; }
    void applyAutomationStrategy();
    void notifyRoomOccupancy(const std::string& room, bool occupied);

    CommandInvoker& getInvoker() { return invoker_; }

    void setSecurityArmed(bool armed);
    bool isSecurityArmed() const { return securityArmed_; }

    void setNightTime(bool isNight);
    bool isNightTime() const { return nightTime_; }

    void reset();

private:
    SmartHomeHub() = default;

    std::vector<std::shared_ptr<SmartDevice>> deviceOrder_;
    std::unordered_map<std::string, std::shared_ptr<SmartDevice>> devices_;

    std::vector<std::shared_ptr<DeviceGroup>> groupOrder_;
    std::unordered_map<std::string, std::shared_ptr<DeviceGroup>> groups_;

    std::vector<std::shared_ptr<IObserver>> observers_;
    std::shared_ptr<IAutomationStrategy> strategy_;
    CommandInvoker invoker_;

    bool securityArmed_ = false;
    bool nightTime_ = false;
};

} // namespace smarthome
