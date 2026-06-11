#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>

#include "breadboard/breadboard.h"
#include "fileinteract/fileinteract.h"

const std::string RESET = "\033[0m";
const std::string YELLOWBG = "\033[1;38;2;0;0;0;43m";
const std::string CYANPOP = "\033[1;36;40m";
const std::string BRIGHTGREEN = "\033[1;32;40m";
const std::string RED = "\033[1;31;40m";
const std::string PURPLEHAZE = "\033[1;35;40m";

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
                    std::cout<<PURPLEHAZE<<"RESULTS = "<<current.queryComponent(CN)<<"\n"<<RESET;
                } else if (type == "-S" || type == "-s") {
                    std::string SN;
                    ss>>SN;
                    std::cout<<PURPLEHAZE<<"RESULTS = "<<current.querySlot(SN)<<"\n"<<RESET;
                } else {
                    std::cout<<RED<<"Structure incorrect de la commande. EXAMPLE : qry type ID. type(-c, composante, -s, slot) \n"<<RESET;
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
                    std::cout<<RED<<"Structure incorrect de la commande. EXAMPLE : upt type ID nvInfo. type(-c, composante, -s, slot) \n"<<RESET;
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
            std::cout<<YELLOWBG<<"\t\t\t\t\t"<<command<<RESET<<std::endl;
            for (auto components : current.ComponentTable){
                std::cout<<BRIGHTGREEN<<"\t"<<components.first<<" : "<<current.ComponentTable[components.first].queryData()<<RESET<<"\n";
            }
            std::cout<<std::endl;
            std::cout<<YELLOWBG<<"| (Sv: Sauvegarder) | (Quit : Quitter) | (Nv : Nouvelle Composante) | (Link : Lier Composante & branchement) |\n| (Upt : Changer l'info d'un branchement & composante) | (Qry : Lire info) | (Rm : enlever composante) |"<<RESET<<CYANPOP<<"@UserIn: "<<BRIGHTGREEN;
        }
    }

    return 0;
}

