#include "patterns/LegacyAdapter.hpp"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace smarthome {

// --- LegacyAnalogLight (Adaptee) ---
LegacyAnalogLight::LegacyAnalogLight(std::string serialId) : serialId_(std::move(serialId)) {}

void LegacyAnalogLight::powerSwitch(bool closeCircuit) {
    circuitClosed_ = closeCircuit;
    if (!circuitClosed_) {
        voltage_ = 0.0;
    }
}

void LegacyAnalogLight::setVoltage(double volts) {
    voltage_ = std::max(0.0, std::min(10.0, volts));
    circuitClosed_ = (voltage_ > 0.0);
}

// --- LegacyLightAdapter (Adapter) ---
LegacyLightAdapter::LegacyLightAdapter(std::string name, std::string room, std::shared_ptr<LegacyAnalogLight> legacyLight)
    : Light(std::move(name), "LegacyAnalog", std::move(room), "LegacyLightAdapter", 60),
      legacyLight_(std::move(legacyLight)) {}

void LegacyLightAdapter::syncHardware() {
    if (!legacyLight_) {
        return;
    }
    if (!poweredOn_ || brightness_ == 0) {
        legacyLight_->powerSwitch(false);
    } else {
        legacyLight_->powerSwitch(true);
        legacyLight_->setVoltage(static_cast<double>(brightness_) / 10.0); // 0..100% -> 0.0..10.0V
    }
}

std::string LegacyLightAdapter::getStatus() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(1)
        << Light::getStatus()
        << " [Legacy Serial=" << (legacyLight_ ? legacyLight_->getSerialId() : "N/A")
        << ", Voltage=" << (legacyLight_ ? legacyLight_->readVoltage() : 0.0) << "V]";
    return oss.str();
}

} // namespace smarthome
