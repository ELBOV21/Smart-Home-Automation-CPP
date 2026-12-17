#include "facade/SmartHomeFacade.hpp"
#include "devices/DoorLock.hpp"
#include "devices/Light.hpp"
#include "devices/MotionSensor.hpp"
#include "devices/SecurityCamera.hpp"
#include "devices/Thermostat.hpp"
#include "patterns/AutomationStrategy.hpp"
#include "patterns/Command.hpp"
#include "patterns/DeviceFactory.hpp"
#include "patterns/LegacyAdapter.hpp"
#include "patterns/Observer.hpp"

#include <iostream>

namespace smarthome {

SmartHomeFacade::SmartHomeFacade() : hub_(SmartHomeHub::getInstance()) {}

void SmartHomeFacade::setupDefaultHome() {
    hub_.reset();

    // Abstract Factory: Two device brand families (EcoBrand & ProBrand)
    EcoBrandFactory ecoFactory;
    ProBrandFactory proFactory;

    // --- Living Room (First Floor) ---
    auto livingLight1 = ecoFactory.createLight("LivingRoomLight1", "LivingRoom");
    auto livingLight2 = proFactory.createLight("LivingRoomLight2", "LivingRoom");
    auto livingThermostat = ecoFactory.createThermostat("LivingRoomThermostat", "LivingRoom");
    auto livingCamera = ecoFactory.createCamera("LivingRoomCamera", "LivingRoom");

    // --- Kitchen (First Floor) including a Legacy Light via Adapter Pattern ---
    auto legacyAnalog = std::make_shared<LegacyAnalogLight>("ANALOG-1998-K1");
    auto kitchenLegacyLight = std::make_shared<LegacyLightAdapter>("KitchenLegacyLight", "Kitchen", legacyAnalog);

    // --- Hallway (First Floor) ---
    auto hallwayLight = ecoFactory.createLight("HallwayLight", "Hallway");
    auto hallwayMotion = ecoFactory.createMotionSensor("HallwayMotionSensor", "Hallway");
    auto frontDoorLock = proFactory.createDoorLock("FrontDoorLock", "Hallway");

    // --- Bedroom (Second Floor) ---
    auto bedroomLight = ecoFactory.createLight("BedroomLight", "Bedroom");
    auto bedroomThermostat = proFactory.createThermostat("BedroomThermostat", "Bedroom");
    auto bedroomMotion = proFactory.createMotionSensor("BedroomMotionSensor", "Bedroom");
    auto bedroomCamera = proFactory.createCamera("BedroomCamera", "Bedroom");

    // Register all devices in Singleton Hub
    for (const std::shared_ptr<SmartDevice>& dev : {
             std::static_pointer_cast<SmartDevice>(livingLight1),
             std::static_pointer_cast<SmartDevice>(livingLight2),
             std::static_pointer_cast<SmartDevice>(livingThermostat),
             std::static_pointer_cast<SmartDevice>(livingCamera),
             std::static_pointer_cast<SmartDevice>(kitchenLegacyLight),
             std::static_pointer_cast<SmartDevice>(hallwayLight),
             std::static_pointer_cast<SmartDevice>(hallwayMotion),
             std::static_pointer_cast<SmartDevice>(frontDoorLock),
             std::static_pointer_cast<SmartDevice>(bedroomLight),
             std::static_pointer_cast<SmartDevice>(bedroomThermostat),
             std::static_pointer_cast<SmartDevice>(bedroomMotion),
             std::static_pointer_cast<SmartDevice>(bedroomCamera)
         }) {
        hub_.registerDevice(dev);
    }

    // --- Composite Pattern: Group by Room ---
    auto livingRoomGroup = std::make_shared<DeviceGroup>("LivingRoomGroup", "Room");
    livingRoomGroup->add(livingLight1);
    livingRoomGroup->add(livingLight2);
    livingRoomGroup->add(livingThermostat);
    livingRoomGroup->add(livingCamera);

    auto kitchenGroup = std::make_shared<DeviceGroup>("KitchenGroup", "Room");
    kitchenGroup->add(kitchenLegacyLight);

    auto hallwayGroup = std::make_shared<DeviceGroup>("HallwayGroup", "Room");
    hallwayGroup->add(hallwayLight);
    hallwayGroup->add(hallwayMotion);
    hallwayGroup->add(frontDoorLock);

    auto bedroomGroup = std::make_shared<DeviceGroup>("BedroomGroup", "Room");
    bedroomGroup->add(bedroomLight);
    bedroomGroup->add(bedroomThermostat);
    bedroomGroup->add(bedroomMotion);
    bedroomGroup->add(bedroomCamera);

    // --- Composite Pattern: Group by Floor (nested groups!) ---
    auto firstFloorGroup = std::make_shared<DeviceGroup>("FirstFloorGroup", "Floor");
    firstFloorGroup->add(livingRoomGroup);
    firstFloorGroup->add(kitchenGroup);
    firstFloorGroup->add(hallwayGroup);

    auto secondFloorGroup = std::make_shared<DeviceGroup>("SecondFloorGroup", "Floor");
    secondFloorGroup->add(bedroomGroup);

    // --- Composite Pattern: Group by Function ---
    auto lightingGroup = std::make_shared<DeviceGroup>("LightingGroup", "Function");
    lightingGroup->add(livingLight1);
    lightingGroup->add(livingLight2);
    lightingGroup->add(kitchenLegacyLight);
    lightingGroup->add(hallwayLight);
    lightingGroup->add(bedroomLight);

    auto securityGroup = std::make_shared<DeviceGroup>("SecurityGroup", "Function");
    securityGroup->add(livingCamera);
    securityGroup->add(bedroomCamera);
    securityGroup->add(hallwayMotion);
    securityGroup->add(bedroomMotion);
    securityGroup->add(frontDoorLock);

    auto wholeHomeGroup = std::make_shared<DeviceGroup>("WholeHome", "House");
    wholeHomeGroup->add(firstFloorGroup);
    wholeHomeGroup->add(secondFloorGroup);

    for (const auto& grp : {
             livingRoomGroup, kitchenGroup, hallwayGroup, bedroomGroup,
             firstFloorGroup, secondFloorGroup, lightingGroup, securityGroup, wholeHomeGroup
         }) {
        hub_.registerGroup(grp);
    }

    // --- Observer Pattern: Wire up automatic event listeners ---
    hub_.registerObserver(std::make_shared<MotionLightObserver>(true));
    hub_.registerObserver(std::make_shared<HeatingSystemObserver>());
    hub_.registerObserver(std::make_shared<SecurityAlertObserver>());

    // Default Strategy
    hub_.setAutomationStrategy(std::make_shared<ComfortStrategy>());

    std::cout << "[Facade] Default Smart Home initialized with "
              << hub_.getAllDevices().size() << " devices and "
              << hub_.getAllGroups().size() << " groups.\n";
}

void SmartHomeFacade::activateMorningRoutine() {
    std::cout << "\n=== [Facade] Activating Morning Routine ===\n";
    hub_.setNightTime(false);
    hub_.setSecurityArmed(false);
    setComfortMode();
    turnOnComponent("LivingRoomGroup");
    turnOnComponent("KitchenGroup");
}

void SmartHomeFacade::activateNightMode() {
    std::cout << "\n=== [Facade] Activating Night Mode ===\n";
    hub_.setNightTime(true);
    turnOffComponent("LightingGroup");
    armSecurity();
    for (const auto& dev : hub_.getAllDevices()) {
        if (auto cam = std::dynamic_pointer_cast<SecurityCamera>(dev)) {
            cam->enableNightVision(true);
        }
    }
}

void SmartHomeFacade::leaveHome() {
    std::cout << "\n=== [Facade] Executing Leave Home Routine ===\n";
    setEnergySavingMode();
    turnOffComponent("LightingGroup");
    if (auto lock = std::dynamic_pointer_cast<DoorLock>(hub_.getDevice("FrontDoorLock"))) {
        hub_.getInvoker().executeCommand(std::make_shared<LockDoorCommand>(lock));
    }
    armSecurity();
}

void SmartHomeFacade::arriveHome() {
    std::cout << "\n=== [Facade] Executing Arrive Home Routine ===\n";
    disarmSecurity();
    setComfortMode();
    turnOnComponent("HallwayLight");
    turnOnComponent("LivingRoomLight1");
}

void SmartHomeFacade::setEnergySavingMode() {
    hub_.setAutomationStrategy(std::make_shared<EnergySavingStrategy>());
}

void SmartHomeFacade::setComfortMode() {
    hub_.setAutomationStrategy(std::make_shared<ComfortStrategy>());
}

bool SmartHomeFacade::turnOnComponent(const std::string& name) {
    auto comp = hub_.getComponent(name);
    if (!comp) {
        std::cout << "[Facade] Component not found: " << name << '\n';
        return false;
    }
    hub_.getInvoker().executeCommand(std::make_shared<TurnOnCommand>(comp));
    return true;
}

bool SmartHomeFacade::turnOffComponent(const std::string& name) {
    auto comp = hub_.getComponent(name);
    if (!comp) {
        std::cout << "[Facade] Component not found: " << name << '\n';
        return false;
    }
    hub_.getInvoker().executeCommand(std::make_shared<TurnOffCommand>(comp));
    return true;
}

bool SmartHomeFacade::queueTurnOnComponent(const std::string& name) {
    auto comp = hub_.getComponent(name);
    if (!comp) {
        std::cout << "[Facade] Component not found: " << name << '\n';
        return false;
    }
    hub_.getInvoker().enqueueCommand(std::make_shared<TurnOnCommand>(comp));
    return true;
}

bool SmartHomeFacade::queueTurnOffComponent(const std::string& name) {
    auto comp = hub_.getComponent(name);
    if (!comp) {
        std::cout << "[Facade] Component not found: " << name << '\n';
        return false;
    }
    hub_.getInvoker().enqueueCommand(std::make_shared<TurnOffCommand>(comp));
    return true;
}

void SmartHomeFacade::processQueuedCommands() {
    hub_.getInvoker().processQueue();
}

bool SmartHomeFacade::undoLastCommand() {
    return hub_.getInvoker().undoLast();
}

bool SmartHomeFacade::dimLight(const std::string& lightName, int brightness) {
    auto light = std::dynamic_pointer_cast<Light>(hub_.getDevice(lightName));
    if (!light) {
        std::cout << "[Facade] Light not found: " << lightName << '\n';
        return false;
    }
    hub_.getInvoker().executeCommand(std::make_shared<DimLightCommand>(light, brightness));
    return true;
}

bool SmartHomeFacade::setThermostatTarget(const std::string& thermostatName, double targetTemp) {
    auto thermostat = std::dynamic_pointer_cast<Thermostat>(hub_.getDevice(thermostatName));
    if (!thermostat) {
        std::cout << "[Facade] Thermostat not found: " << thermostatName << '\n';
        return false;
    }
    hub_.getInvoker().executeCommand(std::make_shared<SetTemperatureCommand>(thermostat, targetTemp));
    return true;
}

bool SmartHomeFacade::simulateMotionDetected(const std::string& sensorName) {
    auto sensor = std::dynamic_pointer_cast<MotionSensor>(hub_.getDevice(sensorName));
    if (!sensor) {
        std::cout << "[Facade] MotionSensor not found: " << sensorName << '\n';
        return false;
    }
    sensor->detectMotion();
    return true;
}

bool SmartHomeFacade::simulateTemperatureDrop(const std::string& thermostatName, double ambientTemp) {
    auto thermostat = std::dynamic_pointer_cast<Thermostat>(hub_.getDevice(thermostatName));
    if (!thermostat) {
        std::cout << "[Facade] Thermostat not found: " << thermostatName << '\n';
        return false;
    }
    thermostat->turnOn();
    thermostat->updateAmbientTemperature(ambientTemp);
    return true;
}

bool SmartHomeFacade::simulateUnexpectedDoorUnlock(const std::string& lockName) {
    auto lock = std::dynamic_pointer_cast<DoorLock>(hub_.getDevice(lockName));
    if (!lock) {
        std::cout << "[Facade] DoorLock not found: " << lockName << '\n';
        return false;
    }
    lock->unlock(true);
    return true;
}

void SmartHomeFacade::simulateRoomOccupancy(const std::string& roomName, bool occupied) {
    hub_.notifyRoomOccupancy(roomName, occupied);
}

void SmartHomeFacade::armSecurity() {
    hub_.setSecurityArmed(true);
    if (auto secGroup = hub_.getGroup("SecurityGroup")) {
        secGroup->turnOn();
    }
}

void SmartHomeFacade::disarmSecurity() {
    hub_.setSecurityArmed(false);
}

void SmartHomeFacade::setNightTime(bool isNight) {
    hub_.setNightTime(isNight);
}

void SmartHomeFacade::printSystemOverview() const {
    std::cout << "\n================ SMART HOME STATUS ================\n";
    std::cout << "Mode     : "
              << (hub_.getAutomationStrategy() ? hub_.getAutomationStrategy()->getName() : "None") << '\n';
    std::cout << "Security : " << (hub_.isSecurityArmed() ? "ARMED" : "DISARMED") << '\n';
    std::cout << "Time     : " << (hub_.isNightTime() ? "NIGHT" : "DAY") << '\n';
    std::cout << "Queue    : " << hub_.getInvoker().getQueueSize()
              << " pending | Undo stack: " << hub_.getInvoker().getHistorySize() << '\n';
    std::cout << "---------------------------------------------------\n";
    if (auto wholeHome = hub_.getGroup("WholeHome")) {
        wholeHome->printHierarchy();
    }
    std::cout << "===================================================\n";
}

void SmartHomeFacade::printGroupHierarchy(const std::string& groupName) const {
    auto group = hub_.getGroup(groupName);
    if (!group) {
        std::cout << "[Facade] Group not found: " << groupName << '\n';
        return;
    }
    group->printHierarchy();
}

} // namespace smarthome
