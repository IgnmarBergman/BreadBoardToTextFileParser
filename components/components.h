#pragma once

#include <vector>
#include <string>

#include "../slotinfo/slotinfo.h"

class Component{
    std::vector<std::string> connectedSlots;
    public:
    std::string name;
    Component(std::string n) : name(n) {}
    int connectSlot(std::string ID);
};
