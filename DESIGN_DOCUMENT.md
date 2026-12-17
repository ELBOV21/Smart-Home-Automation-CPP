# Smart Home Automation System — Architecture & Design Document

## 1. Project Overview

The **Smart Home Automation System** is a modular C++17 application simulating a modern smart home environment. It supports dynamic creation of multi-brand smart devices, hierarchical device organization (by room, floor, and function), seamless integration of legacy hardware, automated event-driven interactions, queued/undoable commands, runtime-switchable automation modes, and smooth device state transitions.

---

## 2. Requirements-to-Design-Pattern Mapping

| PDF Requirement | Design Pattern | Category | Implementation Files |
| :--- | :--- | :--- | :--- |
| Create different types & families of smart devices dynamically; support multiple brands/variants | **Abstract Factory** | Creational | `include/patterns/DeviceFactory.hpp`, `src/patterns/DeviceFactory.cpp` |
| Centralized controller/hub managing all devices in the system | **Singleton** | Creational | `include/core/SmartHomeHub.hpp`, `src/core/SmartHomeHub.cpp` |
| Group devices by room/floor/function; perform operations on individuals & groups uniformly | **Composite** | Structural | `include/core/SmartComponent.hpp`, `include/core/SmartDevice.hpp`, `include/core/DeviceGroup.hpp` |
| Integrate external/legacy devices with incompatible interfaces seamlessly | **Adapter** | Structural | `include/patterns/LegacyAdapter.hpp`, `src/patterns/LegacyAdapter.cpp` |
| Provide a simplified client interface hiding subsystem complexities | **Facade** | Structural | `include/facade/SmartHomeFacade.hpp`, `src/facade/SmartHomeFacade.cpp` |
| Devices automatically communicate updates/alerts to interested components | **Observer** | Behavioral | `include/patterns/Observer.hpp`, `src/patterns/Observer.cpp` |
| Represent user/automated requests as objects that can be queued, executed, and undone | **Command** | Behavioral | `include/patterns/Command.hpp`, `src/patterns/Command.cpp` |
| Switch automation logic modes (Energy Saving / Comfort) at runtime | **Strategy** | Behavioral | `include/patterns/AutomationStrategy.hpp`, `src/patterns/AutomationStrategy.cpp` |
| Handle internal device states (`OFF`, `ON`, `DIMMED`) with clean transitions | **State** | Behavioral | `include/devices/LightStates.hpp`, `src/devices/LightStates.cpp` |

---

## 3. High-Level System Architecture

```mermaid
classDiagram
    class SmartHomeFacade {
        -hub_ : SmartHomeHub&
        +setupDefaultHome()
        +activateMorningRoutine()
        +activateNightMode()
        +leaveHome()
        +arriveHome()
        +setEnergySavingMode()
        +setComfortMode()
        +turnOnComponent(name)
        +turnOffComponent(name)
        +undoLastCommand()
    }

    class SmartHomeHub {
        <<Singleton>>
        -devices_ : map
        -groups_ : map
        -strategy_ : shared_ptr~IAutomationStrategy~
        -invoker_ : CommandInvoker
        +getInstance()$ SmartHomeHub&
        +registerDevice(device)
        +registerGroup(group)
        +setAutomationStrategy(strategy)
    }

    class SmartDeviceFactory {
        <<Abstract Factory>>
        +createLight()*
        +createThermostat()*
        +createCamera()*
        +createDoorLock()*
        +createMotionSensor()*
    }

    class SmartComponent {
        <<Composite Interface>>
        +turnOn()*
        +turnOff()*
        +getStatus()*
    }

    class IObserver {
        <<Observer>>
        +onEvent(event)*
    }

    class ICommand {
        <<Command>>
        +execute()*
        +undo()*
    }

    class IAutomationStrategy {
        <<Strategy>>
        +applyToHome(hub)*
        +handleRoomOccupancy(hub, room, occupied)*
    }

    SmartHomeFacade --> SmartHomeHub : delegates to
    SmartHomeFacade ..> SmartDeviceFactory : creates devices
    SmartHomeHub o-- SmartComponent : manages
    SmartHomeHub o-- IObserver : registers
    SmartHomeHub o-- IAutomationStrategy : active mode
    SmartHomeHub *-- ICommand : executes & queues
```

---

## 4. Detailed Design Pattern Breakdown & Mapped UML Diagrams

### 4.1 Creational Pattern — Abstract Factory
**Problem Solved:** Creating families of devices across multiple brands (`EcoBrand` vs. `ProBrand`) without coupling client code to concrete device classes (`LEDLight` vs. `HalogenLight`, `SmartThermostatA` vs. `SmartThermostatB`, `WirelessCamera` vs. `WiredCamera`). Adding a third brand requires only adding a new concrete factory subclass.

```mermaid
classDiagram
    class SmartDeviceFactory {
        <<interface>>
        +getBrandName()* string
        +createLight(name, room)* shared_ptr~Light~
        +createThermostat(name, room)* shared_ptr~Thermostat~
        +createCamera(name, room)* shared_ptr~SecurityCamera~
        +createDoorLock(name, room)* shared_ptr~DoorLock~
        +createMotionSensor(name, room)* shared_ptr~MotionSensor~
    }

    class EcoBrandFactory {
        +getBrandName() string
        +createLight(name, room) shared_ptr~Light~
        +createThermostat(name, room) shared_ptr~Thermostat~
        +createCamera(name, room) shared_ptr~SecurityCamera~
        +createDoorLock(name, room) shared_ptr~DoorLock~
        +createMotionSensor(name, room) shared_ptr~MotionSensor~
    }

    class ProBrandFactory {
        +getBrandName() string
        +createLight(name, room) shared_ptr~Light~
        +createThermostat(name, room) shared_ptr~Thermostat~
        +createCamera(name, room) shared_ptr~SecurityCamera~
        +createDoorLock(name, room) shared_ptr~DoorLock~
        +createMotionSensor(name, room) shared_ptr~MotionSensor~
    }

    class Light
    class LEDLight
    class HalogenLight
    class Thermostat
    class SmartThermostatA
    class SmartThermostatB
    class SecurityCamera
    class WirelessCamera
    class WiredCamera

    SmartDeviceFactory <|.. EcoBrandFactory
    SmartDeviceFactory <|.. ProBrandFactory

    Light <|-- LEDLight
    Light <|-- HalogenLight
    Thermostat <|-- SmartThermostatA
    Thermostat <|-- SmartThermostatB
    SecurityCamera <|-- WirelessCamera
    SecurityCamera <|-- WiredCamera

    EcoBrandFactory ..> LEDLight : creates
    EcoBrandFactory ..> SmartThermostatA : creates
    EcoBrandFactory ..> WirelessCamera : creates
    ProBrandFactory ..> HalogenLight : creates
    ProBrandFactory ..> SmartThermostatB : creates
    ProBrandFactory ..> WiredCamera : creates
```

---

### 4.2 Creational Pattern — Singleton
**Problem Solved:** Ensures there is exactly one centralized `SmartHomeHub` instance coordinating devices, groups, automation strategy, command history, and security state. Implemented using thread-safe Meyer's Singleton (`static SmartHomeHub instance;`) with deleted copy and move operations.

```mermaid
classDiagram
    class SmartHomeHub {
        -devices_ : unordered_map~string, shared_ptr~SmartDevice~~
        -groups_ : unordered_map~string, shared_ptr~DeviceGroup~~
        -observers_ : vector~shared_ptr~IObserver~~
        -strategy_ : shared_ptr~IAutomationStrategy~
        -invoker_ : CommandInvoker
        -securityArmed_ : bool
        -nightTime_ : bool
        -SmartHomeHub()
        +getInstance()$ SmartHomeHub&
        +registerDevice(device)
        +registerGroup(group)
        +registerObserver(observer)
        +getComponent(name) shared_ptr~SmartComponent~
        +setAutomationStrategy(strategy)
        +setSecurityArmed(armed)
    }
```

---

### 4.3 Structural Pattern — Composite
**Problem Solved:** Organizes devices into recursive hierarchies by **Room** (`LivingRoomGroup`, `BedroomGroup`, `KitchenGroup`, `HallwayGroup`), **Floor** (`FirstFloorGroup`, `SecondFloorGroup`), and **Function** (`LightingGroup`, `SecurityGroup`). Clients invoke `turnOn()`, `turnOff()`, `getStatus()`, and `printHierarchy()` identically on a single device or an entire floor/zone. Shared ownership (`std::shared_ptr<SmartComponent>`) allows one device (e.g., `LivingRoomLight1`) to belong simultaneously to both `LivingRoomGroup` and `LightingGroup`.

```mermaid
classDiagram
    class SmartComponent {
        <<interface>>
        +getName()* string
        +getType()* string
        +isOn()* bool
        +turnOn()*
        +turnOff()*
        +getStatus()* string
        +printHierarchy(indent)*
    }

    class SmartDevice {
        #name_ : string
        #brand_ : string
        #room_ : string
        #poweredOn_ : bool
        +getName() string
        +getBrand() string
        +getRoom() string
        +isOn() bool
        +printHierarchy(indent)
    }

    class DeviceGroup {
        -name_ : string
        -category_ : string
        -children_ : vector~shared_ptr~SmartComponent~~
        +add(component)
        +remove(name) bool
        +turnOn()
        +turnOff()
        +collectDevices(out)
    }

    SmartComponent <|.. SmartDevice
    SmartComponent <|.. DeviceGroup
    DeviceGroup o-- SmartComponent : children
    SmartDevice <|-- Light
    SmartDevice <|-- Thermostat
    SmartDevice <|-- SecurityCamera
    SmartDevice <|-- DoorLock
    SmartDevice <|-- MotionSensor
```

---

### 4.4 Structural Pattern — Adapter
**Problem Solved:** Integrates `LegacyAnalogLight` (which exposes an incompatible `0.0V–10.0V` analog circuit API: `powerSwitch(bool)` and `setVoltage(double)`) into the smart home without modifying the legacy class or the core system. `LegacyLightAdapter` inherits from `Light` and translates `0–100%` brightness and power state into analog voltage signals.

```mermaid
classDiagram
    class Light {
        +turnOn()
        +turnOff()
        +dim(level)
        #syncHardware()
    }

    class LegacyAnalogLight {
        -serialId_ : string
        -circuitClosed_ : bool
        -voltage_ : double
        +powerSwitch(closeCircuit)
        +setVoltage(volts)
        +isCircuitClosed() bool
        +readVoltage() double
    }

    class LegacyLightAdapter {
        -legacyLight_ : shared_ptr~LegacyAnalogLight~
        +getStatus() string
        #syncHardware()
    }

    Light <|-- LegacyLightAdapter
    LegacyLightAdapter o-- LegacyAnalogLight : adapts
```

---

### 4.5 Structural Pattern — Facade
**Problem Solved:** Hides the wiring of factories, hub registration, composite groups, observers, strategies, and command objects behind a clean, high-level API (`SmartHomeFacade`). Clients simply call `setupDefaultHome()`, `activateNightMode()`, `leaveHome()`, `arriveHome()`, `turnOffComponent()`, or `undoLastCommand()`.

```mermaid
classDiagram
    class Client
    class SmartHomeFacade {
        -hub_ : SmartHomeHub&
        +setupDefaultHome()
        +activateMorningRoutine()
        +activateNightMode()
        +leaveHome()
        +arriveHome()
        +setEnergySavingMode()
        +setComfortMode()
        +turnOnComponent(name) bool
        +turnOffComponent(name) bool
        +undoLastCommand() bool
        +printSystemOverview()
    }

    Client --> SmartHomeFacade
    SmartHomeFacade --> SmartHomeHub
    SmartHomeFacade ..> EcoBrandFactory
    SmartHomeFacade ..> ProBrandFactory
    SmartHomeFacade ..> CommandInvoker
    SmartHomeFacade ..> IAutomationStrategy
```

---

### 4.6 Behavioral Pattern — Observer
**Problem Solved:** Decouples event producers (`MotionSensor`, `Thermostat`, `DoorLock`) from reactive automation components:
- `MotionLightObserver`: Automatically turns ON hallway/room lights when motion is detected at night.
- `HeatingSystemObserver`: Responds when a thermostat detects ambient temperature below target.
- `SecurityAlertObserver`: Starts recording on all security cameras and raises an alert when a door is unlocked unexpectedly while security is armed.

```mermaid
classDiagram
    class IObserver {
        <<interface>>
        +onEvent(event)*
    }

    class EventPublisher {
        -observers_ : vector~weak_ptr~IObserver~~
        +subscribe(observer)
        +unsubscribe(observer)
        #notify(event)
    }

    class MotionLightObserver {
        -onlyAtNight_ : bool
        +onEvent(event)
    }

    class HeatingSystemObserver {
        -heatBoostCount_ : int
        +onEvent(event)
    }

    class SecurityAlertObserver {
        -alertCount_ : int
        +onEvent(event)
    }

    class SmartDevice

    EventPublisher <|-- SmartDevice
    EventPublisher o-- IObserver : notifies
    IObserver <|.. MotionLightObserver
    IObserver <|.. HeatingSystemObserver
    IObserver <|.. SecurityAlertObserver
```

---

### 4.7 Behavioral Pattern — Command
**Problem Solved:** Encapsulates user and automated actions as first-class objects (`ICommand`) that can be executed immediately, queued in FIFO order (`CommandInvoker::enqueueCommand` + `processQueue`), composed into routines (`MacroCommand`), and undone accurately (`undoLast`) — including restoring previous per-device states across an entire `DeviceGroup`.

```mermaid
classDiagram
    class ICommand {
        <<interface>>
        +execute()*
        +undo()*
        +getDescription()* string
    }

    class TurnOnCommand {
        -target_ : shared_ptr~SmartComponent~
        -previousStates_ : vector
        +execute()
        +undo()
    }

    class TurnOffCommand {
        -target_ : shared_ptr~SmartComponent~
        -previousStates_ : vector
        +execute()
        +undo()
    }

    class DimLightCommand {
        -light_ : shared_ptr~Light~
        -targetLevel_ : int
        -previousBrightness_ : int
        +execute()
        +undo()
    }

    class SetTemperatureCommand {
        -thermostat_ : shared_ptr~Thermostat~
        -targetTemp_ : double
        -previousTarget_ : double
        +execute()
        +undo()
    }

    class MacroCommand {
        -commands_ : vector~shared_ptr~ICommand~~
        +execute()
        +undo()
    }

    class CommandInvoker {
        -commandQueue_ : queue~shared_ptr~ICommand~~
        -undoHistory_ : stack~shared_ptr~ICommand~~
        +executeCommand(cmd)
        +enqueueCommand(cmd)
        +processQueue()
        +undoLast() bool
    }

    ICommand <|.. TurnOnCommand
    ICommand <|.. TurnOffCommand
    ICommand <|.. DimLightCommand
    ICommand <|.. SetTemperatureCommand
    ICommand <|.. MacroCommand
    MacroCommand o-- ICommand
    CommandInvoker o-- ICommand
```

---

### 4.8 Behavioral Pattern — Strategy
**Problem Solved:** Encapsulates interchangeable home automation modes that can be swapped at runtime without modifying `SmartHomeHub`:
- `EnergySavingStrategy`: Dims active lights to 40%, turns lights off in unoccupied rooms, sets eco thermostat target (`20.0°C`).
- `ComfortStrategy`: Maintains preset comfortable brightness (`85%`) and temperature (`23.0°C`).

```mermaid
classDiagram
    class SmartHomeHub {
        -strategy_ : shared_ptr~IAutomationStrategy~
        +setAutomationStrategy(strategy)
        +notifyRoomOccupancy(room, occupied)
    }

    class IAutomationStrategy {
        <<interface>>
        +getName()* string
        +applyToHome(hub)*
        +handleRoomOccupancy(hub, room, occupied)*
    }

    class EnergySavingStrategy {
        +getName() string
        +applyToHome(hub)
        +handleRoomOccupancy(hub, room, occupied)
    }

    class ComfortStrategy {
        +getName() string
        +applyToHome(hub)
        +handleRoomOccupancy(hub, room, occupied)
    }

    SmartHomeHub o-- IAutomationStrategy
    IAutomationStrategy <|.. EnergySavingStrategy
    IAutomationStrategy <|.. ComfortStrategy
```

---

### 4.9 Behavioral Pattern — State
**Problem Solved:** Eliminates scattered `if/else` state flags inside `Light` by delegating `turnOn()`, `turnOff()`, and `dim(level)` behavior to dedicated state objects (`OffState`, `OnState`, `DimmedState`), ensuring clean and predictable transitions (`OFF` ↔ `ON` ↔ `DIMMED`).

```mermaid
classDiagram
    class Light {
        -state_ : unique_ptr~ILightState~
        -brightness_ : int
        +turnOn()
        +turnOff()
        +dim(level)
        +setState(newState)
        +getStateName() string
    }

    class ILightState {
        <<interface>>
        +getStateName()* string
        +turnOn(light)*
        +turnOff(light)*
        +dim(light, level)*
    }

    class OffState {
        +getStateName() string
        +turnOn(light)
        +turnOff(light)
        +dim(light, level)
    }

    class OnState {
        +getStateName() string
        +turnOn(light)
        +turnOff(light)
        +dim(light, level)
    }

    class DimmedState {
        +getStateName() string
        +turnOn(light)
        +turnOff(light)
        +dim(light, level)
    }

    Light *-- ILightState : delegates to
    ILightState <|.. OffState
    ILightState <|.. OnState
    ILightState <|.. DimmedState
```

---

## 5. Build & Run Instructions (CMake)

```bash
# Configure & Build (Ninja or MinGW Makefiles)
cmake -B build -G Ninja -DCMAKE_CXX_COMPILER=g++
cmake --build build

# Run Automated Unit & Scenario Tests
ctest --test-dir build --output-on-failure

# Run Full Automated Demo (non-interactive)
./build/smart_home.exe --demo

# Run Interactive Mode (choose Demo or Interactive CLI Menu)
./build/smart_home.exe
```
