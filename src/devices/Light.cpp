#include "devices/Light.hpp"

#include <sstream>

namespace smarthome {

Light::Light(std::string name, std::string brand, std::string room, std::string variant, int wattage)
    : SmartDevice(std::move(name), std::move(brand), std::move(room)),
      variant_(std::move(variant)),
      wattage_(wattage),
      state_(std::make_unique<OffState>()) {}

void Light::turnOn() {
    state_->turnOn(*this);
}

void Light::turnOff() {
    state_->turnOff(*this);
}

void Light::dim(int level) {
    state_->dim(*this, level);
}

std::string Light::getStateName() const {
    return state_->getStateName();
}

std::string Light::getStatus() const {
    std::ostringstream oss;
    oss << name_ << " [" << variant_ << " | " << brand_ << " | " << room_
        << "] State=" << getStateName() << " Brightness=" << brightness_
        << "% (" << wattage_ << "W)";
    return oss.str();
}

void Light::setState(std::unique_ptr<ILightState> newState) {
    state_ = std::move(newState);
}

void Light::setBrightnessInternal(int level) {
    brightness_ = level;
    syncHardware();
}

void Light::setPoweredOnInternal(bool on) {
    poweredOn_ = on;
    syncHardware();
}

void Light::emitStateEvent(const std::string& message) {
    notify(DeviceEvent{
        EventType::DeviceStateChanged,
        name_,
        room_,
        message,
        static_cast<double>(brightness_)
    });
}

void Light::syncHardware() {
    // Base lights have no external hardware bridge to mirror
}

} // namespace smarthome
