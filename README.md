# Smart Home Automation System (C++17)

A modular Smart Home Automation System implemented in modern C++17 demonstrating **9 classic Gang of Four (GoF) Design Patterns** across Creational, Structural, and Behavioral categories.

## Design Patterns Used

| Category | Pattern | Implementation |
| :--- | :--- | :--- |
| **Creational** | **Abstract Factory** | `EcoBrandFactory` & `ProBrandFactory` creating families of lights, thermostats, cameras, door locks, and motion sensors |
| **Creational** | **Singleton** | `SmartHomeHub::getInstance()` centralized controller |
| **Structural** | **Composite** | `SmartComponent` / `SmartDevice` / `DeviceGroup` (by Room, Floor, and Function) |
| **Structural** | **Adapter** | `LegacyLightAdapter` integrating `LegacyAnalogLight` (0–10V analog API) |
| **Structural** | **Facade** | `SmartHomeFacade` providing simplified high-level routines (`activateMorningRoutine`, `activateNightMode`, `leaveHome`, `arriveHome`) |
| **Behavioral** | **Observer** | `MotionLightObserver`, `HeatingSystemObserver`, and `SecurityAlertObserver` |
| **Behavioral** | **Command** | Queueable & undoable commands (`TurnOnCommand`, `TurnOffCommand`, `DimLightCommand`, `SetTemperatureCommand`, `MacroCommand`) via `CommandInvoker` |
| **Behavioral** | **Strategy** | Runtime-switchable `EnergySavingStrategy` and `ComfortStrategy` |
| **Behavioral** | **State** | Clean `OFF` ↔ `ON` ↔ `DIMMED` state transitions on `Light` |

See [DESIGN_DOCUMENT.md](DESIGN_DOCUMENT.md) for the full architecture breakdown and mapped Mermaid UML class diagrams.

## Build & Run (CMake)

```bash
# Configure & Build
cmake -B build -G Ninja -DCMAKE_CXX_COMPILER=g++
cmake --build build

# Run Automated Tests
ctest --test-dir build --output-on-failure

# Run Full Automated Demo
./build/smart_home --demo

# Run Interactive CLI Menu
./build/smart_home
```
