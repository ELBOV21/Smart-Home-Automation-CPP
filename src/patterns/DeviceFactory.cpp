#include "patterns/DeviceFactory.hpp"

namespace smarthome {

// --- EcoBrandFactory ---
std::shared_ptr<Light> EcoBrandFactory::createLight(const std::string& name, const std::string& room) const {
    return std::make_shared<LEDLight>(name, getBrandName(), room);
}

std::shared_ptr<Thermostat> EcoBrandFactory::createThermostat(const std::string& name, const std::string& room) const {
    return std::make_shared<SmartThermostatA>(name, getBrandName(), room);
}

std::shared_ptr<SecurityCamera> EcoBrandFactory::createCamera(const std::string& name, const std::string& room) const {
    return std::make_shared<WirelessCamera>(name, getBrandName(), room);
}

std::shared_ptr<DoorLock> EcoBrandFactory::createDoorLock(const std::string& name, const std::string& room) const {
    return std::make_shared<DoorLock>(name, getBrandName(), room);
}

std::shared_ptr<MotionSensor> EcoBrandFactory::createMotionSensor(const std::string& name, const std::string& room) const {
    return std::make_shared<MotionSensor>(name, getBrandName(), room);
}

// --- ProBrandFactory ---
std::shared_ptr<Light> ProBrandFactory::createLight(const std::string& name, const std::string& room) const {
    return std::make_shared<HalogenLight>(name, getBrandName(), room);
}

std::shared_ptr<Thermostat> ProBrandFactory::createThermostat(const std::string& name, const std::string& room) const {
    return std::make_shared<SmartThermostatB>(name, getBrandName(), room);
}

std::shared_ptr<SecurityCamera> ProBrandFactory::createCamera(const std::string& name, const std::string& room) const {
    return std::make_shared<WiredCamera>(name, getBrandName(), room);
}

std::shared_ptr<DoorLock> ProBrandFactory::createDoorLock(const std::string& name, const std::string& room) const {
    return std::make_shared<DoorLock>(name, getBrandName(), room);
}

std::shared_ptr<MotionSensor> ProBrandFactory::createMotionSensor(const std::string& name, const std::string& room) const {
    return std::make_shared<MotionSensor>(name, getBrandName(), room);
}

} // namespace smarthome
