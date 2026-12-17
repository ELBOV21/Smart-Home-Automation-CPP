#include "devices/Thermostat.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>

namespace smarthome {

Thermostat::Thermostat(std::string name, std::string brand, std::string room, std::string variant)
    : SmartDevice(std::move(name), std::move(brand), std::move(room)),
      variant_(std::move(variant)) {}

void Thermostat::turnOn() {
    poweredOn_ = true;
    std::cout << "  [Thermostat:" << name_ << "] Turned ON (Current=" << currentTemp_
              << "C, Target=" << targetTemp_ << "C)\n";
    evaluateClimate();
}

void Thermostat::turnOff() {
    poweredOn_ = false;
    mode_ = ThermostatMode::Off;
    std::cout << "  [Thermostat:" << name_ << "] Turned OFF\n";
}

void Thermostat::setTargetTemperature(double targetTemp) {
    targetTemp_ = targetTemp;
    poweredOn_ = true;
    std::cout << "  [Thermostat:" << name_ << "] Target temperature set to " << targetTemp_ << "C\n";
    evaluateClimate();
}

void Thermostat::updateAmbientTemperature(double currentTemp) {
    currentTemp_ = currentTemp;
    std::cout << "  [Thermostat:" << name_ << "] Ambient temperature reading: " << currentTemp_ << "C\n";
    if (poweredOn_) {
        evaluateClimate();
    }
}

void Thermostat::setMode(ThermostatMode mode) {
    mode_ = mode;
    poweredOn_ = (mode != ThermostatMode::Off);
    std::cout << "  [Thermostat:" << name_ << "] Mode set to " << getModeString() << '\n';
}

void Thermostat::evaluateClimate() {
    if (!poweredOn_) {
        mode_ = ThermostatMode::Off;
        return;
    }

    if (currentTemp_ < targetTemp_ - 0.2) {
        mode_ = ThermostatMode::Heating;
        notify(DeviceEvent{
            EventType::TemperatureBelowTarget,
            name_,
            room_,
            "Temperature (" + std::to_string(currentTemp_) + "C) is below target (" +
                std::to_string(targetTemp_) + "C)",
            targetTemp_ - currentTemp_
        });
    } else if (currentTemp_ > targetTemp_ + 0.2) {
        mode_ = ThermostatMode::Cooling;
    } else {
        notify(DeviceEvent{
            EventType::TemperatureReachedTarget,
            name_,
            room_,
            "Target temperature reached (" + std::to_string(targetTemp_) + "C)",
            currentTemp_
        });
    }
}

std::string Thermostat::getModeString() const {
    switch (mode_) {
        case ThermostatMode::Off:     return "OFF";
        case ThermostatMode::Heating: return "HEATING";
        case ThermostatMode::Cooling: return "COOLING";
    }
    return "UNKNOWN";
}

std::string Thermostat::getStatus() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(1)
        << name_ << " [" << variant_ << " | " << brand_ << " | " << room_
        << "] Mode=" << getModeString()
        << " Current=" << currentTemp_ << "C Target=" << targetTemp_ << "C";
    return oss.str();
}

} // namespace smarthome
