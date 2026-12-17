#include "core/DeviceGroup.hpp"

#include <algorithm>
#include <iostream>
#include <sstream>

namespace smarthome {

DeviceGroup::DeviceGroup(std::string name, std::string category)
    : name_(std::move(name)), category_(std::move(category)) {}

void DeviceGroup::add(const std::shared_ptr<SmartComponent>& component) {
    if (!component) {
        return;
    }
    auto it = std::find_if(children_.begin(), children_.end(), [&](const auto& existing) {
        return existing->getName() == component->getName();
    });
    if (it == children_.end()) {
        children_.push_back(component);
    }
}

bool DeviceGroup::remove(const std::string& componentName) {
    auto it = std::remove_if(children_.begin(), children_.end(), [&](const auto& child) {
        return child->getName() == componentName;
    });
    if (it == children_.end()) {
        return false;
    }
    children_.erase(it, children_.end());
    return true;
}

bool DeviceGroup::isOn() const {
    return std::any_of(children_.begin(), children_.end(), [](const auto& child) {
        return child->isOn();
    });
}

void DeviceGroup::turnOn() {
    std::cout << "[Group] Turning ON " << name_ << " (" << category_ << ")\n";
    for (const auto& child : children_) {
        child->turnOn();
    }
}

void DeviceGroup::turnOff() {
    std::cout << "[Group] Turning OFF " << name_ << " (" << category_ << ")\n";
    for (const auto& child : children_) {
        child->turnOff();
    }
}

std::string DeviceGroup::getStatus() const {
    std::size_t activeCount = 0;
    for (const auto& child : children_) {
        if (child->isOn()) {
            ++activeCount;
        }
    }
    std::ostringstream oss;
    oss << name_ << " [" << category_ << "] (" << activeCount << "/" << children_.size() << " active)";
    return oss.str();
}

void DeviceGroup::printHierarchy(int indent) const {
    std::cout << std::string(indent * 2, ' ') << "+ " << getStatus() << '\n';
    for (const auto& child : children_) {
        child->printHierarchy(indent + 1);
    }
}

void DeviceGroup::collectDevices(std::vector<std::shared_ptr<SmartDevice>>& out) const {
    for (const auto& child : children_) {
        if (auto device = std::dynamic_pointer_cast<SmartDevice>(child)) {
            auto it = std::find(out.begin(), out.end(), device);
            if (it == out.end()) {
                out.push_back(device);
            }
        } else if (auto subGroup = std::dynamic_pointer_cast<DeviceGroup>(child)) {
            subGroup->collectDevices(out);
        }
    }
}

} // namespace smarthome
