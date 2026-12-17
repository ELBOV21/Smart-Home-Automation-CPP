#pragma once

#include "core/SmartComponent.hpp"
#include "patterns/Observer.hpp"

#include <iostream>
#include <string>

namespace smarthome {

// Composite Pattern (Leaf) + Observer Pattern (Subject)
class SmartDevice : public SmartComponent, public EventPublisher {
public:
    SmartDevice(std::string name, std::string brand, std::string room)
        : name_(std::move(name)), brand_(std::move(brand)), room_(std::move(room)) {}

    ~SmartDevice() override = default;

    std::string getName() const override { return name_; }
    std::string getBrand() const { return brand_; }
    std::string getRoom() const { return room_; }
    void setRoom(const std::string& room) { room_ = room; }
    bool isOn() const override { return poweredOn_; }

    void printHierarchy(int indent = 0) const override {
        std::cout << std::string(indent * 2, ' ') << "- " << getStatus() << '\n';
    }

protected:
    std::string name_;
    std::string brand_;
    std::string room_;
    bool poweredOn_ = false;
};

} // namespace smarthome
