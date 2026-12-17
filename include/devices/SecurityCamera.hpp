#pragma once

#include "core/SmartDevice.hpp"

#include <string>

namespace smarthome {

class SecurityCamera : public SmartDevice {
public:
    SecurityCamera(std::string name, std::string brand, std::string room, std::string variant);
    ~SecurityCamera() override = default;

    std::string getType() const override { return variant_; }

    void turnOn() override;
    void turnOff() override;

    void startRecording();
    void stopRecording();
    void enableNightVision(bool enable);

    bool isRecording() const { return recording_; }
    bool isNightVisionEnabled() const { return nightVision_; }
    std::string getStatus() const override;

private:
    std::string variant_;
    bool recording_ = false;
    bool nightVision_ = false;
};

class WirelessCamera : public SecurityCamera {
public:
    WirelessCamera(std::string name, std::string brand, std::string room)
        : SecurityCamera(std::move(name), std::move(brand), std::move(room), "WirelessCamera") {}
};

class WiredCamera : public SecurityCamera {
public:
    WiredCamera(std::string name, std::string brand, std::string room)
        : SecurityCamera(std::move(name), std::move(brand), std::move(room), "WiredCamera") {}
};

} // namespace smarthome
