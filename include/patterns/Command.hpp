#pragma once

#include "core/SmartComponent.hpp"
#include "core/SmartDevice.hpp"
#include "devices/DoorLock.hpp"
#include "devices/Light.hpp"
#include "devices/SecurityCamera.hpp"
#include "devices/Thermostat.hpp"

#include <memory>
#include <queue>
#include <stack>
#include <string>
#include <utility>
#include <vector>

namespace smarthome {

// Command Pattern: Encapsulates requests as queueable & undoable objects
class ICommand {
public:
    virtual ~ICommand() = default;
    virtual void execute() = 0;
    virtual void undo() = 0;
    virtual std::string getDescription() const = 0;
};

// Works on both individual SmartDevices and composite DeviceGroups
class TurnOnCommand : public ICommand {
public:
    explicit TurnOnCommand(std::shared_ptr<SmartComponent> target);
    void execute() override;
    void undo() override;
    std::string getDescription() const override;

private:
    std::shared_ptr<SmartComponent> target_;
    std::vector<std::pair<std::shared_ptr<SmartDevice>, bool>> previousStates_;
};

class TurnOffCommand : public ICommand {
public:
    explicit TurnOffCommand(std::shared_ptr<SmartComponent> target);
    void execute() override;
    void undo() override;
    std::string getDescription() const override;

private:
    std::shared_ptr<SmartComponent> target_;
    std::vector<std::pair<std::shared_ptr<SmartDevice>, bool>> previousStates_;
};

class DimLightCommand : public ICommand {
public:
    DimLightCommand(std::shared_ptr<Light> light, int level);
    void execute() override;
    void undo() override;
    std::string getDescription() const override;

private:
    std::shared_ptr<Light> light_;
    int targetLevel_;
    int previousBrightness_ = 0;
    bool previouslyOn_ = false;
};

class SetTemperatureCommand : public ICommand {
public:
    SetTemperatureCommand(std::shared_ptr<Thermostat> thermostat, double targetTemp);
    void execute() override;
    void undo() override;
    std::string getDescription() const override;

private:
    std::shared_ptr<Thermostat> thermostat_;
    double targetTemp_;
    double previousTarget_ = 22.0;
};

class LockDoorCommand : public ICommand {
public:
    explicit LockDoorCommand(std::shared_ptr<DoorLock> lock);
    void execute() override;
    void undo() override;
    std::string getDescription() const override;

private:
    std::shared_ptr<DoorLock> lock_;
    bool previouslyLocked_ = true;
};

class StartRecordingCommand : public ICommand {
public:
    explicit StartRecordingCommand(std::shared_ptr<SecurityCamera> camera);
    void execute() override;
    void undo() override;
    std::string getDescription() const override;

private:
    std::shared_ptr<SecurityCamera> camera_;
    bool previouslyRecording_ = false;
};

class MacroCommand : public ICommand {
public:
    MacroCommand(std::string name, std::vector<std::shared_ptr<ICommand>> commands);
    void execute() override;
    void undo() override;
    std::string getDescription() const override { return name_; }

private:
    std::string name_;
    std::vector<std::shared_ptr<ICommand>> commands_;
};

// Command Invoker: Supports immediate execution, FIFO command queue, and undo stack
class CommandInvoker {
public:
    void executeCommand(const std::shared_ptr<ICommand>& command);
    void enqueueCommand(const std::shared_ptr<ICommand>& command);
    void processQueue();
    bool undoLast();

    std::size_t getQueueSize() const { return commandQueue_.size(); }
    std::size_t getHistorySize() const { return undoHistory_.size(); }
    void clear();

private:
    std::queue<std::shared_ptr<ICommand>> commandQueue_;
    std::stack<std::shared_ptr<ICommand>> undoHistory_;
};

} // namespace smarthome
