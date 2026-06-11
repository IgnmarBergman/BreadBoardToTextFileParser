#pragma once

#include <vector>
#include <string>

#include "../slot/slot.h"

class Component{
    
    std::string data;
    
    public:
    std::vector<std::string> connectedSlots;
    Component() {data = "empty";}

    int connectSlot(std::string ID);
    int disconnectSlot(std::string ID);
    std::string queryData();
    int updateData(std::string newData);

};
