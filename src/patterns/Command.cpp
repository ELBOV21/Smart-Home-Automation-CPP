#include "patterns/Command.hpp"
#include "core/DeviceGroup.hpp"

#include <iostream>

namespace smarthome {

namespace {
void snapshotComponentStates(
    const std::shared_ptr<SmartComponent>& target,
    std::vector<std::pair<std::shared_ptr<SmartDevice>, bool>>& out) {
    out.clear();
    if (!target) {
        return;
    }
    if (auto device = std::dynamic_pointer_cast<SmartDevice>(target)) {
        out.emplace_back(device, device->isOn());
    } else if (auto group = std::dynamic_pointer_cast<DeviceGroup>(target)) {
        std::vector<std::shared_ptr<SmartDevice>> devices;
        group->collectDevices(devices);
        for (const auto& dev : devices) {
            out.emplace_back(dev, dev->isOn());
        }
    }
}

void restoreComponentStates(const std::vector<std::pair<std::shared_ptr<SmartDevice>, bool>>& snapshot) {
    for (const auto& entry : snapshot) {
        if (entry.second) {
            entry.first->turnOn();
        } else {
            entry.first->turnOff();
        }
    }
}
} // namespace

// --- TurnOnCommand ---
TurnOnCommand::TurnOnCommand(std::shared_ptr<SmartComponent> target) : target_(std::move(target)) {}

void TurnOnCommand::execute() {
    if (!target_) {
        return;
    }
    snapshotComponentStates(target_, previousStates_);
    target_->turnOn();
}

void TurnOnCommand::undo() {
    restoreComponentStates(previousStates_);
}

std::string TurnOnCommand::getDescription() const {
    return "Turn ON " + (target_ ? target_->getName() : "<null>");
}

// --- TurnOffCommand ---
TurnOffCommand::TurnOffCommand(std::shared_ptr<SmartComponent> target) : target_(std::move(target)) {}

void TurnOffCommand::execute() {
    if (!target_) {
        return;
    }
    snapshotComponentStates(target_, previousStates_);
    target_->turnOff();
}

void TurnOffCommand::undo() {
    restoreComponentStates(previousStates_);
}

std::string TurnOffCommand::getDescription() const {
    return "Turn OFF " + (target_ ? target_->getName() : "<null>");
}

// --- DimLightCommand ---
DimLightCommand::DimLightCommand(std::shared_ptr<Light> light, int level)
    : light_(std::move(light)), targetLevel_(level) {}

void DimLightCommand::execute() {
    if (!light_) {
        return;
    }
    previouslyOn_ = light_->isOn();
    previousBrightness_ = light_->getBrightness();
    light_->dim(targetLevel_);
}

void DimLightCommand::undo() {
    if (!light_) {
        return;
    }
    if (!previouslyOn_ || previousBrightness_ == 0) {
        light_->turnOff();
    } else if (previousBrightness_ == 100) {
        light_->turnOn();
    } else {
        light_->dim(previousBrightness_);
    }
}

std::string DimLightCommand::getDescription() const {
    return "Dim " + (light_ ? light_->getName() : "<null>") + " to " + std::to_string(targetLevel_) + "%";
}

// --- SetTemperatureCommand ---
SetTemperatureCommand::SetTemperatureCommand(std::shared_ptr<Thermostat> thermostat, double targetTemp)
    : thermostat_(std::move(thermostat)), targetTemp_(targetTemp) {}

void SetTemperatureCommand::execute() {
    if (!thermostat_) {
        return;
    }
    previousTarget_ = thermostat_->getTargetTemperature();
    thermostat_->setTargetTemperature(targetTemp_);
}

void SetTemperatureCommand::undo() {
    if (!thermostat_) {
        return;
    }
    thermostat_->setTargetTemperature(previousTarget_);
}

std::string SetTemperatureCommand::getDescription() const {
    return "Set " + (thermostat_ ? thermostat_->getName() : "<null>") + " target to " +
           std::to_string(static_cast<int>(targetTemp_)) + "C";
}

// --- LockDoorCommand ---
LockDoorCommand::LockDoorCommand(std::shared_ptr<DoorLock> lock) : lock_(std::move(lock)) {}

void LockDoorCommand::execute() {
    if (!lock_) {
        return;
    }
    previouslyLocked_ = lock_->isLocked();
    lock_->lock();
}

void LockDoorCommand::undo() {
    if (!lock_) {
        return;
    }
    if (!previouslyLocked_) {
        lock_->unlock(false);
    }
}

std::string LockDoorCommand::getDescription() const {
    return "Lock " + (lock_ ? lock_->getName() : "<null>");
}

// --- StartRecordingCommand ---
StartRecordingCommand::StartRecordingCommand(std::shared_ptr<SecurityCamera> camera)
    : camera_(std::move(camera)) {}

void StartRecordingCommand::execute() {
    if (!camera_) {
        return;
    }
    previouslyRecording_ = camera_->isRecording();
    camera_->startRecording();
}

void StartRecordingCommand::undo() {
    if (!camera_) {
        return;
    }
    if (!previouslyRecording_) {
        camera_->stopRecording();
    }
}

std::string StartRecordingCommand::getDescription() const {
    return "Start recording on " + (camera_ ? camera_->getName() : "<null>");
}

// --- MacroCommand ---
MacroCommand::MacroCommand(std::string name, std::vector<std::shared_ptr<ICommand>> commands)
    : name_(std::move(name)), commands_(std::move(commands)) {}

void MacroCommand::execute() {
    for (const auto& cmd : commands_) {
        if (cmd) {
            cmd->execute();
        }
    }
}

void MacroCommand::undo() {
    for (auto it = commands_.rbegin(); it != commands_.rend(); ++it) {
        if (*it) {
            (*it)->undo();
        }
    }
}

// --- CommandInvoker ---
void CommandInvoker::executeCommand(const std::shared_ptr<ICommand>& command) {
    if (!command) {
        return;
    }
    std::cout << "[Command] Executing: " << command->getDescription() << '\n';
    command->execute();
    undoHistory_.push(command);
}

void CommandInvoker::enqueueCommand(const std::shared_ptr<ICommand>& command) {
    if (!command) {
        return;
    }
    std::cout << "[Command] Queued: " << command->getDescription() << '\n';
    commandQueue_.push(command);
}

void CommandInvoker::processQueue() {
    std::cout << "[Command] Processing " << commandQueue_.size() << " queued command(s)...\n";
    while (!commandQueue_.empty()) {
        auto cmd = commandQueue_.front();
        commandQueue_.pop();
        executeCommand(cmd);
    }
}

bool CommandInvoker::undoLast() {
    if (undoHistory_.empty()) {
        std::cout << "[Command] Nothing to undo.\n";
        return false;
    }
    auto cmd = undoHistory_.top();
    undoHistory_.pop();
    std::cout << "[Command] Undoing: " << cmd->getDescription() << '\n';
    cmd->undo();
    return true;
}

void CommandInvoker::clear() {
    while (!commandQueue_.empty()) {
        commandQueue_.pop();
    }
    while (!undoHistory_.empty()) {
        undoHistory_.pop();
    }
}

} // namespace smarthome
