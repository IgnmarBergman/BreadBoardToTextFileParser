#pragma once

#include <iterator>
#include <map>
#include <string>

#include "../slot/slot.h"
#include "../components/components.h"

class BreadBoard{

    std::map<std::string, Slot> SlotTable;
    std::map<std::string, Component> ComponentTable;
    std::string filePath;

public:

    BreadBoard(std::string f) : filePath(f) {}

    //ComponentManagement
    int updateComponent(std::string name, std::string data);
    int removeComponent(std::string name);
    std::string queryComponent(std::string name);

    int unlinkCS(std::string C, std::string ID);
    int linkCS(std::string C, std::string ID);

    //SlotManagement
    int updateSlot(std::string ID, std::string newData);
    int removeSlot(std::string ID);
    std::string querySlot(std::string ID);
};