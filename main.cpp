#include <iostream>
#include <string>

#include "breadboard/breadboard.h"
//#include "components/components.h"
#include "fileinteract/fileinteract.h"

// loader la file

int main(int argc, char* argv[]){

    std::string command = argv[1];

    if (argc>2){
        std::cerr<<"Utilisation incorrect | exemples :\n\tBB nouveau (pour creer un nouveau fichier)\n\tBB *dir (pour ouvrir un fichier existant)"<<std::endl;
    }else if (command == "nouveau"){

        std::string userIN;

        std::cout<<"Veuillez nommer votre projet (ne pas oublier .txt) : \n";
        std::getline(std::cin, userIN);

        newProject(userIN);
    } else {
        
        std::cout<<"loading project\n";
        BreadBoard Current(command);
        Current.loadFile();
        std::cout<<"done!\n";

        //std::cout<<Current.querySlot("60a")<<std::endl;
       // std::cout<<Current.querySlot("up7")<<std::endl;

    }
    /*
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

    
    */
    return 0;
}

