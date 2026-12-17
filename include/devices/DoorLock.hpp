#pragma once

#include "core/SmartDevice.hpp"

#include <string>

namespace smarthome {

class DoorLock : public SmartDevice {
public:
    DoorLock(std::string name, std::string brand, std::string room);
    ~DoorLock() override = default;

    std::string getType() const override { return "DoorLock"; }

    // turnOn engages lock (secured); turnOff unlocks
    void turnOn() override;
    void turnOff() override;

    void lock();
    void unlock(bool unexpected = false);
    bool isLocked() const { return locked_; }
    std::string getStatus() const override;

private:
    bool locked_ = true;
};

} // namespace smarthome
