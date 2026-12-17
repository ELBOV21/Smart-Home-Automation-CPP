#include "patterns/AutomationStrategy.hpp"
#include "core/SmartHomeHub.hpp"
#include "devices/Light.hpp"
#include "devices/Thermostat.hpp"

#include <iostream>

namespace smarthome {

// --- EnergySavingStrategy ---
void EnergySavingStrategy::applyToHome(SmartHomeHub& hub) {
    std::cout << "[Strategy:EnergySaving] Applying eco settings across the home...\n";
    for (const auto& device : hub.getAllDevices()) {
        if (auto light = std::dynamic_pointer_cast<Light>(device)) {
            if (light->isOn()) {
                light->dim(40); // Dim active lights to save energy
            }
        } else if (auto thermostat = std::dynamic_pointer_cast<Thermostat>(device)) {
            thermostat->setTargetTemperature(20.0);
        }
    }
}

void EnergySavingStrategy::handleRoomOccupancy(SmartHomeHub& hub, const std::string& room, bool occupied) {
    std::cout << "[Strategy:EnergySaving] Room '" << room << "' is now "
              << (occupied ? "OCCUPIED" : "UNOCCUPIED") << '\n';
    for (const auto& device : hub.getDevicesInRoom(room)) {
        if (auto light = std::dynamic_pointer_cast<Light>(device)) {
            if (!occupied) {
                light->turnOff();
            } else {
                light->dim(50);
            }
        }
    }
}

// --- ComfortStrategy ---
void ComfortStrategy::applyToHome(SmartHomeHub& hub) {
    std::cout << "[Strategy:Comfort] Applying comfort presets across the home...\n";
    for (const auto& device : hub.getAllDevices()) {
        if (auto light = std::dynamic_pointer_cast<Light>(device)) {
            if (light->isOn()) {
                light->dim(85); // Comfortable ambient brightness
            }
        } else if (auto thermostat = std::dynamic_pointer_cast<Thermostat>(device)) {
            thermostat->setTargetTemperature(23.0);
        }
    }
}

void ComfortStrategy::handleRoomOccupancy(SmartHomeHub& hub, const std::string& room, bool occupied) {
    std::cout << "[Strategy:Comfort] Room '" << room << "' is now "
              << (occupied ? "OCCUPIED" : "UNOCCUPIED") << '\n';
    for (const auto& device : hub.getDevicesInRoom(room)) {
        if (auto light = std::dynamic_pointer_cast<Light>(device)) {
            if (occupied) {
                light->dim(85);
            } else {
                light->dim(30); // Keep gentle welcome lighting
            }
        }
    }
}

} // namespace smarthome
