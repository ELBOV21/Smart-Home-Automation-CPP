#include "devices/SecurityCamera.hpp"

#include <iostream>
#include <sstream>

namespace smarthome {

SecurityCamera::SecurityCamera(std::string name, std::string brand, std::string room, std::string variant)
    : SmartDevice(std::move(name), std::move(brand), std::move(room)),
      variant_(std::move(variant)) {}

void SecurityCamera::turnOn() {
    poweredOn_ = true;
    std::cout << "  [Camera:" << name_ << "] Powered ON (Standby)\n";
}

void SecurityCamera::turnOff() {
    recording_ = false;
    nightVision_ = false;
    poweredOn_ = false;
    std::cout << "  [Camera:" << name_ << "] Powered OFF\n";
}

void SecurityCamera::startRecording() {
    poweredOn_ = true;
    recording_ = true;
    std::cout << "  [Camera:" << name_ << "] Recording STARTED\n";
}

void SecurityCamera::stopRecording() {
    recording_ = false;
    std::cout << "  [Camera:" << name_ << "] Recording STOPPED\n";
}

void SecurityCamera::enableNightVision(bool enable) {
    if (enable) {
        poweredOn_ = true;
    }
    nightVision_ = enable;
    std::cout << "  [Camera:" << name_ << "] Night Vision " << (enable ? "ENABLED" : "DISABLED") << '\n';
}

std::string SecurityCamera::getStatus() const {
    std::ostringstream oss;
    oss << name_ << " [" << variant_ << " | " << brand_ << " | " << room_
        << "] Power=" << (poweredOn_ ? "ON" : "OFF")
        << " Recording=" << (recording_ ? "YES" : "NO")
        << " NightVision=" << (nightVision_ ? "ON" : "OFF");
    return oss.str();
}

} // namespace smarthome
