#include "breadboard.h"
#include <string>


    //ComponentManagement

int BreadBoard::updateComponent(std::string name, std::string newData){
    ComponentTable[name].updateData(newData);
    return 0;
}

int BreadBoard::removeComponent(std::string name){
    for (auto slot : ComponentTable[name].connectedSlots){
        SlotTable.erase(slot);
    }
    ComponentTable.erase(name);
    return 0;
}

std::string BreadBoard::queryComponent(std::string name){
    std::string ConnectedIDS;
    for (auto slot : ComponentTable[name].connectedSlots){
        ConnectedIDS = ConnectedIDS + "{" + slot + "\"" + SlotTable[slot].returnData() + "\"} ";
    }
    return name + " | " + ComponentTable[name].queryData() + " | " + ConnectedIDS;
}

    // LinkManagement

int BreadBoard::unlinkCS(std::string C, std::string ID){
    ComponentTable[C].disconnectSlot(ID);
    SlotTable[ID].disconnectComponent(C);
    SlotTable.erase(ID);
    return 0;
}

int BreadBoard::linkCS(std::string C, std::string ID){
    SlotTable[ID].connectComponent(C);
    ComponentTable[C].connectSlot(ID);
    return 0;
}

    //SlotManagement

int BreadBoard::updateSlot(std::string ID, std::string newData){
    SlotTable[ID].updateData(newData);
    return 0;
}
int BreadBoard::removeSlot(std::string ID){
    for (auto C : SlotTable[ID].connectedComponents){
        ComponentTable[C].disconnectSlot(ID);
    }
    SlotTable.erase(ID);
    return 0;
}
std::string BreadBoard::querySlot(std::string ID){
    return ID + " : " + SlotTable[ID].returnData();
}
