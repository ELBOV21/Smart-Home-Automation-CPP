#pragma once

#include "core/SmartDevice.hpp"

#include <string>

namespace smarthome {

enum class ThermostatMode {
    Off,
    Heating,
    Cooling
};

class Thermostat : public SmartDevice {
public:
    Thermostat(std::string name, std::string brand, std::string room, std::string variant);
    ~Thermostat() override = default;

    std::string getType() const override { return variant_; }

    void turnOn() override;
    void turnOff() override;

    void setTargetTemperature(double targetTemp);
    void updateAmbientTemperature(double currentTemp);
    void setMode(ThermostatMode mode);

    double getCurrentTemperature() const { return currentTemp_; }
    double getTargetTemperature() const { return targetTemp_; }
    ThermostatMode getMode() const { return mode_; }
    std::string getModeString() const;
    std::string getStatus() const override;

private:
    void evaluateClimate();

    std::string variant_;
    double currentTemp_ = 21.0;
    double targetTemp_ = 22.0;
    ThermostatMode mode_ = ThermostatMode::Off;
};

class SmartThermostatA : public Thermostat {
public:
    SmartThermostatA(std::string name, std::string brand, std::string room)
        : Thermostat(std::move(name), std::move(brand), std::move(room), "SmartThermostatA") {}
};

class SmartThermostatB : public Thermostat {
public:
    SmartThermostatB(std::string name, std::string brand, std::string room)
        : Thermostat(std::move(name), std::move(brand), std::move(room), "SmartThermostatB") {}
};

} // namespace smarthome
