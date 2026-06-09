#pragma once

#include <map>
#include <string>
#include <filesystem>

#include "../slotinfo/slotinfo.h"
#include "../components/components.h"

class BreadBoard{

    std::map<std::string, Slot> SlotTable;

public:

    BreadBoard updateFile(std::filesystem::path filePath);

    // ici on passe une reference du ID pour pouvoir utiliser le polymorphisme du ID|SourceID et retourner leurs fonctions individuelles
    int updateSlot(std::string ID, std::string data);
    int removeSlot(std::string ID);
    int linkCS(Component C, std::string ID);
    std::string querySlot(std::string ID);
};