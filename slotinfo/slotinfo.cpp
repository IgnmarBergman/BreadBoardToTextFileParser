#include "slotinfo.h"


// Slot class
std::string Slot::returnData(){
    std::string CC = "\nConnected Components :";
    for (auto current : connectedComponents) {
        CC = CC + "\n\t" + current;
    }
    return data + CC + "\n";
}

int Slot::addData(std::string newData){
    data = newData;
    return 0;
}

int Slot::ConnectComponent(std::string ComponentName){
    connectedComponents.push_back(ComponentName);
    return 0;
}

