#pragma once

#include <memory>
#include <string>
#include <vector>

namespace smarthome {

enum class EventType {
    MotionDetected,
    MotionCleared,
    TemperatureBelowTarget,
    TemperatureReachedTarget,
    DoorUnlocked,
    DoorLocked,
    DeviceStateChanged,
    SecurityAlert
};

struct DeviceEvent {
    EventType type;
    std::string sourceName;
    std::string room;
    std::string message;
    double numericValue = 0.0;
};

// Observer Pattern: Subscriber interface
class IObserver {
public:
    virtual ~IObserver() = default;
    virtual void onEvent(const DeviceEvent& event) = 0;
};

// Observer Pattern: Publisher / Subject mixin
class EventPublisher {
public:
    virtual ~EventPublisher() = default;

    void subscribe(const std::shared_ptr<IObserver>& observer);
    void unsubscribe(const std::shared_ptr<IObserver>& observer);

protected:
    void notify(const DeviceEvent& event) const;

private:
    std::vector<std::weak_ptr<IObserver>> observers_;
};

// Concrete Observer 1: Motion detection triggers hallway/room light
class MotionLightObserver : public IObserver {
public:
    explicit MotionLightObserver(bool onlyAtNight = true);
    void onEvent(const DeviceEvent& event) override;

private:
    bool onlyAtNight_;
};

// Concrete Observer 2: Thermostat below target triggers heating system boost
class HeatingSystemObserver : public IObserver {
public:
    void onEvent(const DeviceEvent& event) override;
    int getHeatBoostCount() const { return heatBoostCount_; }

private:
    int heatBoostCount_ = 0;
};

// Concrete Observer 3: Unexpected door unlock while armed triggers cameras & alert
class SecurityAlertObserver : public IObserver {
public:
    void onEvent(const DeviceEvent& event) override;
    int getAlertCount() const { return alertCount_; }

private:
    int alertCount_ = 0;
};

} // namespace smarthome
