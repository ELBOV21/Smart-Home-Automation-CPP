#pragma once

#include "core/SmartDevice.hpp"
#include "devices/LightStates.hpp"

#include <memory>
#include <string>

namespace smarthome {

// Context for the State Pattern (OFF, ON, DIMMED)
class Light : public SmartDevice {
public:
    Light(std::string name, std::string brand, std::string room, std::string variant, int wattage);
    ~Light() override = default;

    std::string getType() const override { return variant_; }

    void turnOn() override;
    void turnOff() override;
    virtual void dim(int level);

    int getBrightness() const { return brightness_; }
    std::string getStateName() const;
    std::string getStatus() const override;

    // Internal hooks used by ILightState concrete states
    void setState(std::unique_ptr<ILightState> newState);
    void setBrightnessInternal(int level);
    void setPoweredOnInternal(bool on);
    void emitStateEvent(const std::string& message);

protected:
    // Hook for subclasses like LegacyLightAdapter to mirror hardware changes
    virtual void syncHardware();

    std::string variant_;
    int wattage_;
    int brightness_ = 0;
    std::unique_ptr<ILightState> state_;
};

class LEDLight : public Light {
public:
    LEDLight(std::string name, std::string brand, std::string room)
        : Light(std::move(name), std::move(brand), std::move(room), "LEDLight", 9) {}
};

class HalogenLight : public Light {
public:
    HalogenLight(std::string name, std::string brand, std::string room)
        : Light(std::move(name), std::move(brand), std::move(room), "HalogenLight", 42) {}
};

} // namespace smarthome
