#pragma once

#include "core/SmartDevice.hpp"

#include <string>

namespace smarthome {

class MotionSensor : public SmartDevice {
public:
    MotionSensor(std::string name, std::string brand, std::string room);
    ~MotionSensor() override = default;

    std::string getType() const override { return "MotionSensor"; }

    void turnOn() override;
    void turnOff() override;

    void detectMotion();
    void clearMotion();
    bool isMotionDetected() const { return motionDetected_; }
    std::string getStatus() const override;

private:
    bool motionDetected_ = false;
};

} // namespace smarthome
