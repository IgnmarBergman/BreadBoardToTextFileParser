#include <fstream>
#include <iostream>
#include <string>
#include <sstream>

#include "fileinteract.h"


int newProject(std::string dir){

    std::ofstream new_project(dir);

    if (!new_project.is_open()) {
        std::cerr<<"Erreur, impossible de créer/ouvrir le fichier!"<<std::endl;
        return 1;
    }

    new_project<< "COMMENT INTERPRETER CES DONNEES: {ID correspond a un branchement present sur un \"breadboard\" de taille standart {63 colonnes(1 partant du coté droit jusqua 63 au coté gauche), des rangées qui vont de 'a' jusqu'a 'j' avec une separation entre le 'e' et le 'f', deux rangée positive avec 50 trous(une sur le bas, une autre sur le haut), deux rangées negative avec 50 trous(une sur le bas, une autre sur le haut)}. Il y a deux type de ID, un ID standart et un ID source. NOMENCLATURE DES ID : ID standart:{int,char}, ID source{char, char, int}. Example de ID standart: {a57}, ici ont parle du branchement situé a la colonne 57 et la rangée a. Example de ID source: {up7}, ici ont parle du branchement situé sur la partie u(upper) du breadboard ayant le symbol p(positif) a la septieme colonne a partir du coté droit du breadboard. Pour un ID source 'u' peut etre 'l' pour (lower) et 'p' peut etre 'n' pour (negatif). Vers la partie supérieur de ce fichier text, une zone nommé MESSAGE est suivi d'une espace reservé pour un prompt. Cette zone peut servir a demander de l'aide sur des problemes ayant lieu sur le breadboard physique. Vers le bas du documents text une zone nommée COMPOSANTE prendra note de toute les composantes présentes dans le circuit ainsi que leurs branchement et des informations suplementaires, la nomenclature ce fera comme ceci: {Nom | ID des branchements connectés | description}.}\n\n";
    new_project<< "MESSAGE {\n\n#\n}\n\n";
    new_project<<"COMPOSANTES {\n\n}\n\n";

    new_project.close();

    return 0;
}

int updateFile(BreadBoard& current, std::string filepath){
    std::ofstream project(filepath);

    if (!project.is_open()) {
        std::cerr<<"Erreur, impossible de créer/ouvrir le fichier!"<<std::endl;
        return 1;
    }
    project<< "COMMENT INTERPRETER CES DONNEES: {ID correspond a un branchement present sur un \"breadboard\" de taille standart {63 colonnes(1 partant du coté droit jusqua 63 au coté gauche), des rangées qui vont de 'a' jusqu'a 'j' avec une separation entre le 'e' et le 'f', deux rangée positive avec 50 trous(une sur le bas, une autre sur le haut), deux rangées negative avec 50 trous(une sur le bas, une autre sur le haut)}. Il y a deux type de ID, un ID standart et un ID source. NOMENCLATURE DES ID : ID standart:{int,char}, ID source{char, char, int}. Example de ID standart: {a57}, ici ont parle du branchement situé a la colonne 57 et la rangée a. Example de ID source: {up7}, ici ont parle du branchement situé sur la partie u(upper) du breadboard ayant le symbol p(positif) a la septieme colonne a partir du coté droit du breadboard. Pour un ID source 'u' peut etre 'l' pour (lower) et 'p' peut etre 'n' pour (negatif). Vers la partie supérieur de ce fichier text, une zone nommé MESSAGE est suivi d'une espace reservé pour un prompt. Cette zone peut servir a demander de l'aide sur des problemes ayant lieu sur le breadboard physique. Vers le bas du documents text une zone nommée COMPOSANTE prendra note de toute les composantes présentes dans le circuit ainsi que leurs branchement et des informations suplementaires, la nomenclature ce fera comme ceci: {Nom | ID des branchements connectés | description}.}\n\n";
    project<< "MESSAGE {\n\n";
    project<<current.data<<"\n#\n";
    project<<"}\n\n";
    project<<"COMPOSANTES {\n\n";
    for (auto C : current.ComponentTable){
        project<<current.queryComponent(C.first)<<"\n";
    }
    project<<"}\n\n";

    project.close();

    return 0;
}

int loadFile(BreadBoard& current, std::string filePath){
    std::ifstream workingProject(filePath);

    if (!workingProject.is_open()){
        std::cerr<<"Impossible d'ouvrir le fichier | exemple d'utilisation : \n\tBB dir\n";
        return 1;
    }

    //skip le haut du document
    for (int i=0; i<4; i++){
        workingProject.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    
    //lire le message
    std::string MESSAGE;
    while (true){
        std::string line;
        std::getline(workingProject, line);
        if (line == "#"){
            break;
        }
        MESSAGE = MESSAGE + line;
        
        //en cas de fichier mal structure
        if (workingProject.eof()) {
            std::cout<<"Erreur de lecture de MESSAGE\n";
            return 1;
        }
    }

    current.data = MESSAGE;

    //skip entre MESSAGE et COMPOSANTES
    for (int i=0; i<4; i++){
        workingProject.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    while (true){
        std::string line;
        std::getline(workingProject, line);
        if (line == "}"){
            break;
        }
        if (workingProject.eof()){
            break;
        }

        std::stringstream ss(line);

        // lire le nom
        std::string ComponentName;
        ss>>ComponentName;
        ss.ignore();
        ss.ignore();
        
        //lire les data
        std::string Data;
        std::string currentString;
        while (true){
            ss>>currentString;
            if (currentString == "|") break;
            if (!Data.empty()) {
                Data += " ";
            }
            Data += currentString;
            currentString = "";
            
        }
        current.updateComponent(ComponentName, Data);

        //lire les ID et leurs Info
        char discard;
        while (ss>>discard){
            if (discard == '{'){
                std::string id;
                std::string iddata;
                std::getline(ss, id, '"');
                std::getline(ss, iddata, '"');

                ss>>discard;

                current.updateSlot(id, iddata);
                current.linkCS(ComponentName, id);

            }
        }

        
    }

    workingProject.close();
    return 0;
}