#pragma once

#include "devices/Light.hpp"

#include <memory>
#include <string>

namespace smarthome {

// Adaptee: External/Legacy analog light with an incompatible interface (0..10V)
class LegacyAnalogLight {
public:
    explicit LegacyAnalogLight(std::string serialId);

    void powerSwitch(bool closeCircuit);
    void setVoltage(double volts); // 0.0V to 10.0V
    bool isCircuitClosed() const { return circuitClosed_; }
    double readVoltage() const { return voltage_; }
    std::string getSerialId() const { return serialId_; }

private:
    std::string serialId_;
    bool circuitClosed_ = false;
    double voltage_ = 0.0;
};

// Adapter Pattern: Wraps LegacyAnalogLight so it works seamlessly as a Light/SmartDevice
class LegacyLightAdapter : public Light {
public:
    LegacyLightAdapter(std::string name, std::string room, std::shared_ptr<LegacyAnalogLight> legacyLight);

    std::string getStatus() const override;
    std::shared_ptr<LegacyAnalogLight> getAdaptee() const { return legacyLight_; }

protected:
    void syncHardware() override;

private:
    std::shared_ptr<LegacyAnalogLight> legacyLight_;
};

} // namespace smarthome
