#pragma once

#include <string>

namespace smarthome {

class Light;

// State Pattern: Abstract state for Light internal state transitions (OFF, ON, DIMMED)
class ILightState {
public:
    virtual ~ILightState() = default;

    virtual std::string getStateName() const = 0;
    virtual void turnOn(Light& light) = 0;
    virtual void turnOff(Light& light) = 0;
    virtual void dim(Light& light, int level) = 0;
};

class OffState : public ILightState {
public:
    std::string getStateName() const override { return "OFF"; }
    void turnOn(Light& light) override;
    void turnOff(Light& light) override;
    void dim(Light& light, int level) override;
};

class OnState : public ILightState {
public:
    std::string getStateName() const override { return "ON"; }
    void turnOn(Light& light) override;
    void turnOff(Light& light) override;
    void dim(Light& light, int level) override;
};

class DimmedState : public ILightState {
public:
    std::string getStateName() const override { return "DIMMED"; }
    void turnOn(Light& light) override;
    void turnOff(Light& light) override;
    void dim(Light& light, int level) override;
};

} // namespace smarthome
