#include "components.h"
#include <pstl/glue_algorithm_defs.h>
#include <algorithm>

int Component::connectSlot(std::string ID){
    connectedSlots.push_back(ID);
    return 0;
}

int Component::disconnectSlot(std::string ID){
    connectedSlots.erase(std::remove(connectedSlots.begin(), connectedSlots.end(), ID), connectedSlots.end());
    return 0;
}

std::string Component::queryData(){
    std::string CC = "\nConnected Slots :";
    for (auto current : connectedSlots) {
        CC = CC + "\n\t" + current;
    }
    return data + CC + "\n";
}

int Component::updateData(std::string newData){
    data = newData;
    return 0;
}
