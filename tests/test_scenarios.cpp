#include "core/SmartHomeHub.hpp"
#include "devices/DoorLock.hpp"
#include "devices/Light.hpp"
#include "devices/MotionSensor.hpp"
#include "devices/SecurityCamera.hpp"
#include "devices/Thermostat.hpp"
#include "facade/SmartHomeFacade.hpp"
#include "patterns/AutomationStrategy.hpp"
#include "patterns/Command.hpp"
#include "patterns/DeviceFactory.hpp"
#include "patterns/LegacyAdapter.hpp"
#include "patterns/Observer.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>

using namespace smarthome;

namespace {

void testSingletonHub() {
    auto& hub1 = SmartHomeHub::getInstance();
    auto& hub2 = SmartHomeHub::getInstance();
    assert(&hub1 == &hub2);
    std::cout << "[PASS] Singleton Pattern (SmartHomeHub)\n";
}

void testAbstractFactory() {
    EcoBrandFactory eco;
    ProBrandFactory pro;

    auto led = eco.createLight("EcoL1", "LivingRoom");
    auto halogen = pro.createLight("ProL1", "LivingRoom");
    auto thermoA = eco.createThermostat("EcoT1", "LivingRoom");
    auto thermoB = pro.createThermostat("ProT1", "Bedroom");
    auto wifiCam = eco.createCamera("EcoCam", "Hallway");
    auto wiredCam = pro.createCamera("ProCam", "Hallway");

    assert(led->getType() == "LEDLight" && led->getBrand() == "EcoBrand");
    assert(halogen->getType() == "HalogenLight" && halogen->getBrand() == "ProBrand");
    assert(thermoA->getType() == "SmartThermostatA");
    assert(thermoB->getType() == "SmartThermostatB");
    assert(wifiCam->getType() == "WirelessCamera");
    assert(wiredCam->getType() == "WiredCamera");
    std::cout << "[PASS] Abstract Factory Pattern (EcoBrandFactory & ProBrandFactory)\n";
}

void testCompositePattern() {
    EcoBrandFactory eco;
    auto l1 = eco.createLight("L1", "LivingRoom");
    auto l2 = eco.createLight("L2", "Kitchen");

    auto livingGroup = std::make_shared<DeviceGroup>("LivingRoomGroup", "Room");
    livingGroup->add(l1);

    auto kitchenGroup = std::make_shared<DeviceGroup>("KitchenGroup", "Room");
    kitchenGroup->add(l2);

    auto firstFloor = std::make_shared<DeviceGroup>("FirstFloorGroup", "Floor");
    firstFloor->add(livingGroup);
    firstFloor->add(kitchenGroup);

    firstFloor->turnOn();
    assert(l1->isOn() && l2->isOn() && firstFloor->isOn());

    firstFloor->turnOff();
    assert(!l1->isOn() && !l2->isOn() && !firstFloor->isOn());
    std::cout << "[PASS] Composite Pattern (Nested Room/Floor DeviceGroups)\n";
}

void testAdapterPattern() {
    auto legacyHardware = std::make_shared<LegacyAnalogLight>("OLD-99");
    auto adapter = std::make_shared<LegacyLightAdapter>("VintageLamp", "Kitchen", legacyHardware);

    adapter->turnOn();
    assert(adapter->isOn() && legacyHardware->isCircuitClosed());
    assert(std::fabs(legacyHardware->readVoltage() - 10.0) < 0.01);

    adapter->dim(45);
    assert(adapter->getStateName() == "DIMMED");
    assert(std::fabs(legacyHardware->readVoltage() - 4.5) < 0.01);

    adapter->turnOff();
    assert(!adapter->isOn() && !legacyHardware->isCircuitClosed());
    assert(std::fabs(legacyHardware->readVoltage() - 0.0) < 0.01);
    std::cout << "[PASS] Adapter Pattern (LegacyAnalogLight -> LegacyLightAdapter)\n";
}

void testStatePattern() {
    LEDLight light("StateTestLight", "EcoBrand", "Bedroom");
    assert(light.getStateName() == "OFF" && light.getBrightness() == 0);

    light.turnOn();
    assert(light.getStateName() == "ON" && light.getBrightness() == 100);

    light.dim(35);
    assert(light.getStateName() == "DIMMED" && light.getBrightness() == 35);

    light.dim(100);
    assert(light.getStateName() == "ON" && light.getBrightness() == 100);

    light.dim(0);
    assert(light.getStateName() == "OFF" && light.getBrightness() == 0);

    light.dim(60);
    assert(light.getStateName() == "DIMMED" && light.getBrightness() == 60);

    light.turnOff();
    assert(light.getStateName() == "OFF" && light.getBrightness() == 0);
    std::cout << "[PASS] State Pattern (OFF / ON / DIMMED transitions)\n";
}

void testCommandPattern() {
    auto& hub = SmartHomeHub::getInstance();
    hub.reset();

    EcoBrandFactory eco;
    auto bLight1 = eco.createLight("B1", "Bedroom");
    auto bLight2 = eco.createLight("B2", "Bedroom");
    bLight1->turnOn();
    bLight2->turnOff();

    auto bedroomLights = std::make_shared<DeviceGroup>("BedroomLights", "Function");
    bedroomLights->add(bLight1);
    bedroomLights->add(bLight2);

    CommandInvoker invoker;
    invoker.enqueueCommand(std::make_shared<TurnOffCommand>(bedroomLights));
    invoker.enqueueCommand(std::make_shared<DimLightCommand>(bLight2, 50));
    assert(invoker.getQueueSize() == 2);

    invoker.processQueue();
    assert(invoker.getQueueSize() == 0);
    assert(!bLight1->isOn());
    assert(bLight2->isOn() && bLight2->getBrightness() == 50);

    // Undo DimLightCommand -> bLight2 turns back off
    assert(invoker.undoLast());
    assert(!bLight2->isOn());

    // Undo TurnOffCommand on group -> bLight1 restored to ON, bLight2 stays OFF
    assert(invoker.undoLast());
    assert(bLight1->isOn() && !bLight2->isOn());
    std::cout << "[PASS] Command Pattern (Queue, Execute, Group & Light Undo)\n";
}

void testObserverPattern() {
    auto& hub = SmartHomeHub::getInstance();
    hub.reset();

    EcoBrandFactory eco;
    auto hallwayLight = eco.createLight("HallwayLight", "Hallway");
    auto hallwaySensor = eco.createMotionSensor("HallwaySensor", "Hallway");
    auto thermostat = eco.createThermostat("LivingThermo", "LivingRoom");
    auto doorLock = eco.createDoorLock("FrontDoor", "Hallway");
    auto camera = eco.createCamera("FrontCam", "Hallway");

    hub.registerDevice(hallwayLight);
    hub.registerDevice(hallwaySensor);
    hub.registerDevice(thermostat);
    hub.registerDevice(doorLock);
    hub.registerDevice(camera);

    auto motionObs = std::make_shared<MotionLightObserver>(true);
    auto heatObs = std::make_shared<HeatingSystemObserver>();
    auto secObs = std::make_shared<SecurityAlertObserver>();
    hub.registerObserver(motionObs);
    hub.registerObserver(heatObs);
    hub.registerObserver(secObs);

    // 1. Motion at night triggers hallway light
    hub.setNightTime(true);
    assert(!hallwayLight->isOn());
    hallwaySensor->detectMotion();
    assert(hallwayLight->isOn());

    // 2. Thermostat below target notifies heating observer
    thermostat->turnOn();
    thermostat->setTargetTemperature(23.0);
    thermostat->updateAmbientTemperature(18.0);
    assert(heatObs->getHeatBoostCount() >= 1);

    // 3. Unexpected door unlock while armed starts camera recording + alert
    hub.setSecurityArmed(true);
    assert(!camera->isRecording());
    doorLock->unlock(true);
    assert(camera->isRecording());
    assert(secObs->getAlertCount() == 1);

    std::cout << "[PASS] Observer Pattern (Motion->Light, Temp->Heat, Unlock->Camera+Alert)\n";
}

void testStrategyAndFacade() {
    SmartHomeFacade facade;
    facade.setupDefaultHome();

    auto& hub = SmartHomeHub::getInstance();
    auto livingLight1 = std::dynamic_pointer_cast<Light>(hub.getDevice("LivingRoomLight1"));
    auto livingThermo = std::dynamic_pointer_cast<Thermostat>(hub.getDevice("LivingRoomThermostat"));
    assert(livingLight1 && livingThermo);

    livingLight1->turnOn();
    facade.setEnergySavingMode();
    assert(livingLight1->getBrightness() == 40);
    assert(std::fabs(livingThermo->getTargetTemperature() - 20.0) < 0.01);

    facade.simulateRoomOccupancy("LivingRoom", false);
    assert(!livingLight1->isOn());

    facade.setComfortMode();
    assert(std::fabs(livingThermo->getTargetTemperature() - 23.0) < 0.01);
    facade.simulateRoomOccupancy("LivingRoom", true);
    assert(livingLight1->isOn() && livingLight1->getBrightness() == 85);

    facade.leaveHome();
    assert(hub.isSecurityArmed());
    assert(!livingLight1->isOn());

    std::cout << "[PASS] Strategy & Facade Patterns (Runtime Mode Switch & Routines)\n";
}

} // namespace

int main() {
    std::cout << "=== Running Smart Home Automation Automated Tests ===\n";
    testSingletonHub();
    testAbstractFactory();
    testCompositePattern();
    testAdapterPattern();
    testStatePattern();
    testCommandPattern();
    testObserverPattern();
    testStrategyAndFacade();
    std::cout << "\nALL 8 TEST SUITES PASSED SUCCESSFULLY!\n";
    return 0;
}
