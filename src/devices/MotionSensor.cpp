#include "devices/MotionSensor.hpp"

#include <iostream>
#include <sstream>

namespace smarthome {

MotionSensor::MotionSensor(std::string name, std::string brand, std::string room)
    : SmartDevice(std::move(name), std::move(brand), std::move(room)) {
    poweredOn_ = true;
}

void MotionSensor::turnOn() {
    poweredOn_ = true;
    std::cout << "  [MotionSensor:" << name_ << "] ARMED / ON\n";
}

void MotionSensor::turnOff() {
    poweredOn_ = false;
    motionDetected_ = false;
    std::cout << "  [MotionSensor:" << name_ << "] OFF\n";
}

void MotionSensor::detectMotion() {
    if (!poweredOn_) {
        std::cout << "  [MotionSensor:" << name_ << "] Sensor is OFF, ignoring motion\n";
        return;
    }
    motionDetected_ = true;
    std::cout << "  [MotionSensor:" << name_ << "] Motion DETECTED in " << room_ << "!\n";
    notify(DeviceEvent{
        EventType::MotionDetected,
        name_,
        room_,
        "Movement detected in " + room_,
        1.0
    });
}

void MotionSensor::clearMotion() {
    motionDetected_ = false;
    std::cout << "  [MotionSensor:" << name_ << "] Motion cleared in " << room_ << '\n';
    notify(DeviceEvent{
        EventType::MotionCleared,
        name_,
        room_,
        "Area clear in " + room_,
        0.0
    });
}

std::string MotionSensor::getStatus() const {
    std::ostringstream oss;
    oss << name_ << " [MotionSensor | " << brand_ << " | " << room_
        << "] Active=" << (poweredOn_ ? "YES" : "NO")
        << " Motion=" << (motionDetected_ ? "DETECTED" : "NONE");
    return oss.str();
}

} // namespace smarthome
