#include "components.h"

int Component::connectSlot(std::string ID){
    connectedSlots.push_back(ID);
    return 0;
}

