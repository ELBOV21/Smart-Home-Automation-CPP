#include "devices/LightStates.hpp"
#include "devices/Light.hpp"

#include <algorithm>
#include <iostream>
#include <memory>

namespace smarthome {

namespace {
int clampBrightness(int level) {
    return std::max(0, std::min(100, level));
}
} // namespace

// --- OffState ---
void OffState::turnOn(Light& light) {
    light.setPoweredOnInternal(true);
    light.setBrightnessInternal(100);
    light.setState(std::make_unique<OnState>());
    std::cout << "  [Light:" << light.getName() << "] OFF -> ON (100%)\n";
    light.emitStateEvent("Transitioned OFF -> ON");
}

void OffState::turnOff(Light& light) {
    std::cout << "  [Light:" << light.getName() << "] Already OFF\n";
}

void OffState::dim(Light& light, int level) {
    int clamped = clampBrightness(level);
    if (clamped == 0) {
        std::cout << "  [Light:" << light.getName() << "] Remains OFF (0%)\n";
        return;
    }
    if (clamped == 100) {
        turnOn(light);
        return;
    }
    light.setPoweredOnInternal(true);
    light.setBrightnessInternal(clamped);
    light.setState(std::make_unique<DimmedState>());
    std::cout << "  [Light:" << light.getName() << "] OFF -> DIMMED (" << clamped << "%)\n";
    light.emitStateEvent("Transitioned OFF -> DIMMED (" + std::to_string(clamped) + "%)");
}

// --- OnState ---
void OnState::turnOn(Light& light) {
    std::cout << "  [Light:" << light.getName() << "] Already ON (100%)\n";
}

void OnState::turnOff(Light& light) {
    light.setPoweredOnInternal(false);
    light.setBrightnessInternal(0);
    light.setState(std::make_unique<OffState>());
    std::cout << "  [Light:" << light.getName() << "] ON -> OFF (0%)\n";
    light.emitStateEvent("Transitioned ON -> OFF");
}

void OnState::dim(Light& light, int level) {
    int clamped = clampBrightness(level);
    if (clamped == 0) {
        turnOff(light);
        return;
    }
    if (clamped == 100) {
        std::cout << "  [Light:" << light.getName() << "] Already at 100% (ON)\n";
        return;
    }
    light.setPoweredOnInternal(true);
    light.setBrightnessInternal(clamped);
    light.setState(std::make_unique<DimmedState>());
    std::cout << "  [Light:" << light.getName() << "] ON -> DIMMED (" << clamped << "%)\n";
    light.emitStateEvent("Transitioned ON -> DIMMED (" + std::to_string(clamped) + "%)");
}

// --- DimmedState ---
void DimmedState::turnOn(Light& light) {
    light.setPoweredOnInternal(true);
    light.setBrightnessInternal(100);
    light.setState(std::make_unique<OnState>());
    std::cout << "  [Light:" << light.getName() << "] DIMMED -> ON (100%)\n";
    light.emitStateEvent("Transitioned DIMMED -> ON");
}

void DimmedState::turnOff(Light& light) {
    light.setPoweredOnInternal(false);
    light.setBrightnessInternal(0);
    light.setState(std::make_unique<OffState>());
    std::cout << "  [Light:" << light.getName() << "] DIMMED -> OFF (0%)\n";
    light.emitStateEvent("Transitioned DIMMED -> OFF");
}

void DimmedState::dim(Light& light, int level) {
    int clamped = clampBrightness(level);
    if (clamped == 0) {
        turnOff(light);
        return;
    }
    if (clamped == 100) {
        turnOn(light);
        return;
    }
    light.setBrightnessInternal(clamped);
    std::cout << "  [Light:" << light.getName() << "] DIMMED brightness updated to " << clamped << "%\n";
    light.emitStateEvent("Updated DIMMED brightness to " + std::to_string(clamped) + "%");
}

} // namespace smarthome
