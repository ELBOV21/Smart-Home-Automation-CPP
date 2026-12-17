#pragma once

#include "core/SmartComponent.hpp"
#include "core/SmartDevice.hpp"

#include <memory>
#include <string>
#include <vector>

namespace smarthome {

// Composite Pattern: Composite node holding devices and/or nested DeviceGroups
class DeviceGroup : public SmartComponent {
public:
    DeviceGroup(std::string name, std::string category);

    void add(const std::shared_ptr<SmartComponent>& component);
    bool remove(const std::string& componentName);
    const std::vector<std::shared_ptr<SmartComponent>>& getChildren() const { return children_; }

    std::string getName() const override { return name_; }
    std::string getCategory() const { return category_; }
    std::string getType() const override { return "DeviceGroup(" + category_ + ")"; }
    bool isOn() const override;

    void turnOn() override;
    void turnOff() override;
    std::string getStatus() const override;
    void printHierarchy(int indent = 0) const override;

    // Recursively collects unique SmartDevice pointers in this group
    void collectDevices(std::vector<std::shared_ptr<SmartDevice>>& out) const;

private:
    std::string name_;
    std::string category_;
    std::vector<std::shared_ptr<SmartComponent>> children_;
};

} // namespace smarthome
