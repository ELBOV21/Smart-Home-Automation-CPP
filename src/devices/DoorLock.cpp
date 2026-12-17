#include "devices/DoorLock.hpp"

#include <iostream>
#include <sstream>

namespace smarthome {

DoorLock::DoorLock(std::string name, std::string brand, std::string room)
    : SmartDevice(std::move(name), std::move(brand), std::move(room)) {
    poweredOn_ = true;
    locked_ = true;
}

void DoorLock::turnOn() {
    lock();
}

void DoorLock::turnOff() {
    unlock(false);
}

void DoorLock::lock() {
    locked_ = true;
    poweredOn_ = true;
    std::cout << "  [DoorLock:" << name_ << "] LOCKED\n";
    notify(DeviceEvent{
        EventType::DoorLocked,
        name_,
        room_,
        "Door locked",
        1.0
    });
}

void DoorLock::unlock(bool unexpected) {
    locked_ = false;
    poweredOn_ = false;
    std::cout << "  [DoorLock:" << name_ << "] UNLOCKED"
              << (unexpected ? " (UNEXPECTED!)" : "") << '\n';
    notify(DeviceEvent{
        EventType::DoorUnlocked,
        name_,
        room_,
        unexpected ? "Unexpected door unlock detected!" : "Door unlocked normally",
        unexpected ? 1.0 : 0.0
    });
}

std::string DoorLock::getStatus() const {
    std::ostringstream oss;
    oss << name_ << " [DoorLock | " << brand_ << " | " << room_
        << "] Status=" << (locked_ ? "LOCKED" : "UNLOCKED");
    return oss.str();
}

} // namespace smarthome
