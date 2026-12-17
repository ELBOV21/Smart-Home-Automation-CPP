#pragma once

#include <string>

namespace smarthome {

// Composite Pattern: Component interface shared by individual devices and device groups
class SmartComponent {
public:
    virtual ~SmartComponent() = default;

    virtual std::string getName() const = 0;
    virtual std::string getType() const = 0;
    virtual bool isOn() const = 0;
    virtual void turnOn() = 0;
    virtual void turnOff() = 0;
    virtual std::string getStatus() const = 0;
    virtual void printHierarchy(int indent = 0) const = 0;
};

} // namespace smarthome
