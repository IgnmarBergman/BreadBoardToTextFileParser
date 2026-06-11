#include "slot.h"
#include "algorithm"
#include <pstl/glue_algorithm_defs.h>


// Slot class
std::string Slot::returnData(){
    return data;
}

int Slot::updateData(std::string newData){
    data = newData;
    return 0;
}

int Slot::connectComponent(std::string ComponentName){
    connectedComponents.push_back(ComponentName);
    return 0;
}

int Slot::disconnectComponent(std::string ComponentName){
    connectedComponents.erase(std::remove(connectedComponents.begin(), connectedComponents.end(), ComponentName), connectedComponents.end());
    return 0;
}
