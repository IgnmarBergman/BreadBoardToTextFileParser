#include "breadboard.h"


int BreadBoard::updateSlot(std::string ID, std::string data){
    SlotTable[ID].addData(data);
    return 0;
}
int BreadBoard::removeSlot(std::string ID){
    SlotTable.erase(ID);
    return 0;
}
int BreadBoard::linkCS(Component C, std::string ID){
    SlotTable[ID].ConnectComponent(C.name);
    C.connectSlot(ID);
    return 0;
}
std::string BreadBoard::querySlot(std::string ID){
    return ID + " :\n" + SlotTable[ID].returnData();
}
