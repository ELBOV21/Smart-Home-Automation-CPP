#pragma once

#include "devices/DoorLock.hpp"
#include "devices/Light.hpp"
#include "devices/MotionSensor.hpp"
#include "devices/SecurityCamera.hpp"
#include "devices/Thermostat.hpp"

#include <memory>
#include <string>

namespace smarthome {

// Abstract Factory Pattern: Creates families of smart devices by brand/line
class SmartDeviceFactory {
public:
    virtual ~SmartDeviceFactory() = default;

    virtual std::string getBrandName() const = 0;
    virtual std::shared_ptr<Light> createLight(const std::string& name, const std::string& room) const = 0;
    virtual std::shared_ptr<Thermostat> createThermostat(const std::string& name, const std::string& room) const = 0;
    virtual std::shared_ptr<SecurityCamera> createCamera(const std::string& name, const std::string& room) const = 0;
    virtual std::shared_ptr<DoorLock> createDoorLock(const std::string& name, const std::string& room) const = 0;
    virtual std::shared_ptr<MotionSensor> createMotionSensor(const std::string& name, const std::string& room) const = 0;
};

// Concrete Factory 1: EcoBrand (LEDLight, SmartThermostatA, WirelessCamera)
class EcoBrandFactory : public SmartDeviceFactory {
public:
    std::string getBrandName() const override { return "EcoBrand"; }
    std::shared_ptr<Light> createLight(const std::string& name, const std::string& room) const override;
    std::shared_ptr<Thermostat> createThermostat(const std::string& name, const std::string& room) const override;
    std::shared_ptr<SecurityCamera> createCamera(const std::string& name, const std::string& room) const override;
    std::shared_ptr<DoorLock> createDoorLock(const std::string& name, const std::string& room) const override;
    std::shared_ptr<MotionSensor> createMotionSensor(const std::string& name, const std::string& room) const override;
};

// Concrete Factory 2: ProBrand (HalogenLight, SmartThermostatB, WiredCamera)
class ProBrandFactory : public SmartDeviceFactory {
public:
    std::string getBrandName() const override { return "ProBrand"; }
    std::shared_ptr<Light> createLight(const std::string& name, const std::string& room) const override;
    std::shared_ptr<Thermostat> createThermostat(const std::string& name, const std::string& room) const override;
    std::shared_ptr<SecurityCamera> createCamera(const std::string& name, const std::string& room) const override;
    std::shared_ptr<DoorLock> createDoorLock(const std::string& name, const std::string& room) const override;
    std::shared_ptr<MotionSensor> createMotionSensor(const std::string& name, const std::string& room) const override;
};

} // namespace smarthome
