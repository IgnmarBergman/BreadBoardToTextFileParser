#include <cctype>
#include <cstdlib>
#include <iostream>
#include <sstream>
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

 
        BreadBoard current;
        if (loadFile(current, command)){
            std::cerr<<"Erreur de lecture de fichier\n";
        }

        std::cout<<"Appuyer sur enter pour demarrer le programme\n";
        std::string line;
        while (std::getline(std::cin, line)){
            if (line == "quit" || line == "Quit"){
                break;
            }

            std::system("clear");
            std::stringstream ss(line);
            std::string keyWord;
            ss>>keyWord;
            if (keyWord == "Nv" || keyWord == "nv"){
                std::string NCN;
                std::string newData;
                ss>>NCN;
                while (!ss.eof()){
                    std::string word;
                    ss>>word;
                    newData += word + " ";
                }
                current.updateComponent(NCN,newData);
            } else if (keyWord == "Rm" || keyWord == "rm"){
                std::string CN;
                ss>>CN;
                current.removeComponent(CN);
            } else if (keyWord == "Link" || keyWord == "link"){
                std::string CN;
                std::string SN;
                ss>>CN;
                ss>>SN;
                current.linkCS(CN, SN);
            } else if (keyWord == "Qry" || keyWord == "qry"){
                std::string type;
                ss>>type;
                if (type=="-C" || type == "-c"){
                    std::string CN;
                    ss>>CN;
                    std::cout<<"RESULTS = "<<current.queryComponent(CN)<<"\n";
                } else if (type == "-S" || type == "-s") {
                    std::string SN;
                    ss>>SN;
                    std::cout<<"RESULTS = "<<current.querySlot(SN)<<"\n";
                } else {
                    std::cout<<"Structure incorrect de la commande. EXAMPLE : qry type ID. type(-c, composante, -s, slot) \n";
                }
            } else if (keyWord== "Upt" || keyWord == "upt"){
                std::string type;
                ss>>type;
                if (type=="-C" || type == "-c"){
                    std::string CN;
                    ss>>CN;
                    std::string newData;
                    while (!ss.eof()){
                        std::string wordbuffer;
                        ss>>wordbuffer;
                        newData += wordbuffer + " ";
                    }
                    current.updateComponent(CN, newData);
                } else if (type == "-S" || type == "-s") {
                        std::string SN;
                        ss>>SN;
                        std::string newData;
                        while (!ss.eof()){
                            std::string wordbuffer;
                            ss>>wordbuffer;
                            newData += wordbuffer + " ";
                        }
                        current.updateSlot(SN, newData);
                } else {
                    std::cout<<"Structure incorrect de la commande. EXAMPLE : upt type ID nvInfo. type(-c, composante, -s, slot) \n";
                }
            } else if (keyWord == "rm" || keyWord == "Rm"){
                std::string CN;
                ss>>CN;
                current.removeComponent(CN);
            } else if (keyWord == "Sv" || keyWord == "sv"){
                std::string path;
                ss>>path;
                if (path.empty()){
                    std::cout<<"svp specifier le chemin du fichier.txt\n";
                }
                updateFile(current, path);
            }
            std::cout<<command<<std::endl;
            for (auto components : current.ComponentTable){
                std::cout<<"\t"<<components.first<<" : "<<current.ComponentTable[components.first].queryData()<<"\n";
            }
            std::cout<<"\033[1;38;2;0;0;0;48;2;120;125;0m| (Sv: Sauvegarder) | (Quit : Quitter) | (Nv : Nouvelle Composante) | (Link : Lier Composante & branchement) |\n| (Upt : Changer l'info d'un branchement & composante) | (Qry : Lire info) | (Rm : enlever composante) |\033[0m\033[1;36;40m@UserIn: \033[0m";
        }
    }

    return 0;
}

