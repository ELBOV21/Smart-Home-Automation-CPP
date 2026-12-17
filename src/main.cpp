#include "facade/SmartHomeFacade.hpp"

#include <iostream>
#include <limits>
#include <string>

using namespace smarthome;

namespace {

void printSectionHeader(const std::string& title) {
    std::cout << "\n============================================================\n";
    std::cout << "  " << title << '\n';
    std::cout << "============================================================\n";
}

void runAutomatedDemo(SmartHomeFacade& home) {
    printSectionHeader("1. INITIALIZATION (Abstract Factory + Singleton + Adapter + Composite)");
    home.setupDefaultHome();
    home.printSystemOverview();

    printSectionHeader("2. COMPOSITE PATTERN (Operating on Individual Devices & Groups)");
    std::cout << "-> Turning ON LivingRoomGroup (affects LEDLight, HalogenLight, Thermostat, Camera):\n";
    home.turnOnComponent("LivingRoomGroup");
    std::cout << "\n-> Turning ON KitchenGroup (includes LegacyLightAdapter -> 10.0V analog):\n";
    home.turnOnComponent("KitchenGroup");
    std::cout << "\n-> Dimming KitchenLegacyLight to 50% (Adapter translates to 5.0V):\n";
    home.dimLight("KitchenLegacyLight", 50);
    home.printGroupHierarchy("KitchenGroup");

    printSectionHeader("3. STATE PATTERN (Light OFF -> ON -> DIMMED -> OFF Transitions)");
    home.turnOnComponent("BedroomLight");       // OFF -> ON
    home.dimLight("BedroomLight", 45);          // ON -> DIMMED (45%)
    home.dimLight("BedroomLight", 75);          // DIMMED -> DIMMED (75%)
    home.dimLight("BedroomLight", 0);           // DIMMED -> OFF (0%)
    home.turnOnComponent("BedroomLight");       // OFF -> ON

    printSectionHeader("4. COMMAND PATTERN (Execution, Queuing & Undo)");
    std::cout << "-> Queuing two commands: Turn OFF BedroomGroup, Turn OFF LivingRoomLight2\n";
    home.queueTurnOffComponent("BedroomGroup");
    home.queueTurnOffComponent("LivingRoomLight2");
    home.processQueuedCommands();

    std::cout << "\n-> Undoing last two commands (restores LivingRoomLight2 & BedroomGroup):\n";
    home.undoLastCommand();
    home.undoLastCommand();

    printSectionHeader("5. OBSERVER PATTERN (Motion, Temperature Drop, Security Alert)");
    std::cout << "-> Scenario A: Motion Detection Triggers Hallway Light at Night\n";
    home.setNightTime(true);
    home.turnOffComponent("HallwayLight");
    home.simulateMotionDetected("HallwayMotionSensor");

    std::cout << "\n-> Scenario B: Thermostat Below Target Triggers Heating Signal\n";
    home.setThermostatTarget("LivingRoomThermostat", 24.0);
    home.simulateTemperatureDrop("LivingRoomThermostat", 18.5);

    std::cout << "\n-> Scenario C: Unexpected Door Unlock While Armed Triggers Cameras + Alert\n";
    home.armSecurity();
    home.simulateUnexpectedDoorUnlock("FrontDoorLock");

    printSectionHeader("6. STRATEGY PATTERN (Runtime Switch: Energy Saving vs Comfort)");
    home.setEnergySavingMode();
    home.simulateRoomOccupancy("LivingRoom", false); // Turns off lights in unoccupied room
    home.setComfortMode();
    home.simulateRoomOccupancy("LivingRoom", true);  // Restores comfort brightness (85%)

    printSectionHeader("7. FACADE PATTERN (High-Level Home Routines)");
    home.activateNightMode();
    home.leaveHome();
    home.arriveHome();
    home.printSystemOverview();
}

void runInteractiveMenu(SmartHomeFacade& home) {
    home.setupDefaultHome();

    while (true) {
        std::cout << "\n================ SMART HOME CONTROL MENU ================\n"
                  << " 1. Show System Overview\n"
                  << " 2. Turn ON Device or Group (Command)\n"
                  << " 3. Turn OFF Device or Group (Command)\n"
                  << " 4. Dim a Light (State + Command)\n"
                  << " 5. Set Thermostat Target Temperature (Command)\n"
                  << " 6. Queue Turn OFF Command & Process Queue\n"
                  << " 7. Undo Last Command\n"
                  << " 8. Switch Automation Mode (Energy Saving / Comfort)\n"
                  << " 9. Simulate Motion Detection (Observer)\n"
                  << "10. Simulate Temperature Drop (Observer)\n"
                  << "11. Simulate Unexpected Door Unlock (Observer)\n"
                  << "12. Simulate Room Occupancy Change (Strategy)\n"
                  << "13. Run Facade Routine (Morning / Night / Leave / Arrive)\n"
                  << "14. Run Full Automated Demo\n"
                  << " 0. Exit\n"
                  << "=========================================================\n"
                  << "Select option: ";

        int choice = -1;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 0) {
            std::cout << "Goodbye!\n";
            break;
        }

        switch (choice) {
            case 1:
                home.printSystemOverview();
                break;
            case 2: {
                std::string name;
                std::cout << "Enter device or group name (e.g. LivingRoomGroup, BedroomLight): ";
                std::getline(std::cin, name);
                home.turnOnComponent(name);
                break;
            }
            case 3: {
                std::string name;
                std::cout << "Enter device or group name (e.g. LightingGroup, BedroomGroup): ";
                std::getline(std::cin, name);
                home.turnOffComponent(name);
                break;
            }
            case 4: {
                std::string name;
                int level = 50;
                std::cout << "Enter light name (e.g. LivingRoomLight1, KitchenLegacyLight): ";
                std::getline(std::cin, name);
                std::cout << "Enter brightness (0-100): ";
                std::cin >> level;
                home.dimLight(name, level);
                break;
            }
            case 5: {
                std::string name;
                double temp = 22.0;
                std::cout << "Enter thermostat name (e.g. LivingRoomThermostat): ";
                std::getline(std::cin, name);
                std::cout << "Enter target temperature (C): ";
                std::cin >> temp;
                home.setThermostatTarget(name, temp);
                break;
            }
            case 6: {
                std::string name;
                std::cout << "Enter device/group name to queue Turn OFF: ";
                std::getline(std::cin, name);
                home.queueTurnOffComponent(name);
                home.processQueuedCommands();
                break;
            }
            case 7:
                home.undoLastCommand();
                break;
            case 8: {
                int modeChoice = 1;
                std::cout << "1. Energy Saving Mode\n2. Comfort Mode\nSelect mode: ";
                std::cin >> modeChoice;
                if (modeChoice == 1) {
                    home.setEnergySavingMode();
                } else {
                    home.setComfortMode();
                }
                break;
            }
            case 9: {
                std::string sensor;
                std::cout << "Enter sensor name (e.g. HallwayMotionSensor): ";
                std::getline(std::cin, sensor);
                home.setNightTime(true);
                home.simulateMotionDetected(sensor);
                break;
            }
            case 10: {
                std::string thermo;
                double ambient = 18.0;
                std::cout << "Enter thermostat name (e.g. LivingRoomThermostat): ";
                std::getline(std::cin, thermo);
                std::cout << "Enter simulated ambient temperature (C): ";
                std::cin >> ambient;
                home.simulateTemperatureDrop(thermo, ambient);
                break;
            }
            case 11: {
                home.armSecurity();
                home.simulateUnexpectedDoorUnlock("FrontDoorLock");
                break;
            }
            case 12: {
                std::string room;
                int occ = 0;
                std::cout << "Enter room name (e.g. LivingRoom, Bedroom, Kitchen): ";
                std::getline(std::cin, room);
                std::cout << "Occupied? (1=Yes, 0=No): ";
                std::cin >> occ;
                home.simulateRoomOccupancy(room, occ != 0);
                break;
            }
            case 13: {
                int r = 1;
                std::cout << "1. Morning Routine\n2. Night Mode\n3. Leave Home\n4. Arrive Home\nSelect: ";
                std::cin >> r;
                if (r == 1) home.activateMorningRoutine();
                else if (r == 2) home.activateNightMode();
                else if (r == 3) home.leaveHome();
                else if (r == 4) home.arriveHome();
                break;
            }
            case 14:
                runAutomatedDemo(home);
                break;
            default:
                std::cout << "Unknown option.\n";
                break;
        }
    }
}

} // namespace

int main(int argc, char* argv[]) {
    SmartHomeFacade home;

    if (argc > 1 && std::string(argv[1]) == "--demo") {
        runAutomatedDemo(home);
        return 0;
    }

    std::cout << "============================================================\n"
              << "       SMART HOME AUTOMATION SYSTEM (C++17)\n"
              << "============================================================\n"
              << "1. Run Full Automated Demo (All 9 Design Patterns)\n"
              << "2. Launch Interactive Control Menu\n"
              << "Select mode [1/2]: ";

    int mode = 1;
    if (!(std::cin >> mode)) {
        runAutomatedDemo(home);
        return 0;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (mode == 2) {
        runInteractiveMenu(home);
    } else {
        runAutomatedDemo(home);
    }
    return 0;
}
