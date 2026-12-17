#include "patterns/Observer.hpp"
#include "core/SmartHomeHub.hpp"
#include "devices/Light.hpp"
#include "devices/SecurityCamera.hpp"

#include <algorithm>
#include <iostream>

namespace smarthome {

void EventPublisher::subscribe(const std::shared_ptr<IObserver>& observer) {
    if (!observer) {
        return;
    }
    auto it = std::find_if(observers_.begin(), observers_.end(), [&](const auto& weakObs) {
        return weakObs.lock() == observer;
    });
    if (it == observers_.end()) {
        observers_.push_back(observer);
    }
}

void EventPublisher::unsubscribe(const std::shared_ptr<IObserver>& observer) {
    observers_.erase(
        std::remove_if(observers_.begin(), observers_.end(), [&](const auto& weakObs) {
            auto locked = weakObs.lock();
            return !locked || locked == observer;
        }),
        observers_.end()
    );
}

void EventPublisher::notify(const DeviceEvent& event) const {
    for (const auto& weakObs : observers_) {
        if (auto obs = weakObs.lock()) {
            obs->onEvent(event);
        }
    }
}

// --- MotionLightObserver ---
MotionLightObserver::MotionLightObserver(bool onlyAtNight) : onlyAtNight_(onlyAtNight) {}

void MotionLightObserver::onEvent(const DeviceEvent& event) {
    if (event.type != EventType::MotionDetected) {
        return;
    }

    auto& hub = SmartHomeHub::getInstance();
    if (onlyAtNight_ && !hub.isNightTime()) {
        std::cout << "  [Observer:MotionLight] Motion in " << event.room
                  << " during daytime; keeping lights unchanged.\n";
        return;
    }

    std::cout << "  [Observer:MotionLight] Motion in " << event.room
              << " at night -> Turning ON room lights!\n";
    for (const auto& device : hub.getDevicesInRoom(event.room)) {
        if (auto light = std::dynamic_pointer_cast<Light>(device)) {
            light->turnOn();
        }
    }
}

// --- HeatingSystemObserver ---
void HeatingSystemObserver::onEvent(const DeviceEvent& event) {
    if (event.type != EventType::TemperatureBelowTarget) {
        return;
    }
    ++heatBoostCount_;
    std::cout << "  [Observer:HeatingSystem] Received signal from " << event.sourceName
              << " (" << event.room << "): " << event.message
              << " -> Increasing heating output!\n";
}

// --- SecurityAlertObserver ---
void SecurityAlertObserver::onEvent(const DeviceEvent& event) {
    if (event.type != EventType::DoorUnlocked) {
        return;
    }

    auto& hub = SmartHomeHub::getInstance();
    if (!hub.isSecurityArmed()) {
        return;
    }

    ++alertCount_;
    std::cout << "  [Observer:SecurityAlert] *** SECURITY ALERT *** "
              << event.sourceName << " unlocked while security is ARMED! (" << event.message << ")\n";

    for (const auto& device : hub.getAllDevices()) {
        if (auto cam = std::dynamic_pointer_cast<SecurityCamera>(device)) {
            cam->enableNightVision(hub.isNightTime());
            cam->startRecording();
        }
    }
}

} // namespace smarthome
