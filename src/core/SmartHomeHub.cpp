#include "core/SmartHomeHub.hpp"

#include <iostream>

namespace smarthome {

SmartHomeHub& SmartHomeHub::getInstance() {
    static SmartHomeHub instance;
    return instance;
}

void SmartHomeHub::registerDevice(const std::shared_ptr<SmartDevice>& device) {
    if (!device) {
        return;
    }
    if (devices_.find(device->getName()) == devices_.end()) {
        deviceOrder_.push_back(device);
    }
    devices_[device->getName()] = device;
    for (const auto& observer : observers_) {
        device->subscribe(observer);
    }
}

void SmartHomeHub::registerGroup(const std::shared_ptr<DeviceGroup>& group) {
    if (!group) {
        return;
    }
    if (groups_.find(group->getName()) == groups_.end()) {
        groupOrder_.push_back(group);
    }
    groups_[group->getName()] = group;
}

void SmartHomeHub::registerObserver(const std::shared_ptr<IObserver>& observer) {
    if (!observer) {
        return;
    }
    observers_.push_back(observer);
    for (const auto& device : deviceOrder_) {
        device->subscribe(observer);
    }
}

std::shared_ptr<SmartDevice> SmartHomeHub::getDevice(const std::string& name) const {
    auto it = devices_.find(name);
    return it != devices_.end() ? it->second : nullptr;
}

std::shared_ptr<DeviceGroup> SmartHomeHub::getGroup(const std::string& name) const {
    auto it = groups_.find(name);
    return it != groups_.end() ? it->second : nullptr;
}

std::shared_ptr<SmartComponent> SmartHomeHub::getComponent(const std::string& name) const {
    if (auto device = getDevice(name)) {
        return device;
    }
    return getGroup(name);
}

std::vector<std::shared_ptr<SmartDevice>> SmartHomeHub::getAllDevices() const {
    return deviceOrder_;
}

std::vector<std::shared_ptr<DeviceGroup>> SmartHomeHub::getAllGroups() const {
    return groupOrder_;
}

std::vector<std::shared_ptr<SmartDevice>> SmartHomeHub::getDevicesInRoom(const std::string& room) const {
    std::vector<std::shared_ptr<SmartDevice>> result;
    for (const auto& device : deviceOrder_) {
        if (device->getRoom() == room) {
            result.push_back(device);
        }
    }
    return result;
}

void SmartHomeHub::setAutomationStrategy(std::shared_ptr<IAutomationStrategy> strategy) {
    strategy_ = std::move(strategy);
    if (strategy_) {
        std::cout << "[Hub] Automation Strategy switched to: " << strategy_->getName() << '\n';
        strategy_->applyToHome(*this);
    }
}

void SmartHomeHub::applyAutomationStrategy() {
    if (strategy_) {
        strategy_->applyToHome(*this);
    }
}

void SmartHomeHub::notifyRoomOccupancy(const std::string& room, bool occupied) {
    if (strategy_) {
        strategy_->handleRoomOccupancy(*this, room, occupied);
    }
}

void SmartHomeHub::setSecurityArmed(bool armed) {
    securityArmed_ = armed;
    std::cout << "[Hub] Security System is now " << (armed ? "ARMED" : "DISARMED") << '\n';
}

void SmartHomeHub::setNightTime(bool isNight) {
    nightTime_ = isNight;
    std::cout << "[Hub] Environment time set to: " << (isNight ? "NIGHT" : "DAY") << '\n';
}

void SmartHomeHub::reset() {
    deviceOrder_.clear();
    devices_.clear();
    groupOrder_.clear();
    groups_.clear();
    observers_.clear();
    strategy_.reset();
    invoker_.clear();
    securityArmed_ = false;
    nightTime_ = false;
}

} // namespace smarthome
