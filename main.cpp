#include <iostream>
#include <string>

#include "breadboard/breadboard.h"
#include "components/components.h"

// reorganiser le dossier
// apprendre sur dereferencing
// apprendre sur le heap et le stack
// apprendre sur les vtable et dynamic_cast
// apprendre sur les shared pointers

int main(){
    
    BreadBoard BB;

    std::string ID = "a3";
    std::string ID2 = "u7p";

    Component R1("R1");

    BB.updateSlot(ID, "proprietees du slot\n");
    BB.updateSlot(ID2, "proprietees du sourceslot\n");
    BB.linkCS(R1, ID);
    BB.linkCS(R1, ID2);
    std::cout<<BB.querySlot(ID)<<std::endl;
    std::cout<<BB.querySlot(ID2)<<std::endl;
    BB.removeSlot(ID);
    BB.removeSlot(ID2);

    return 0;
}

