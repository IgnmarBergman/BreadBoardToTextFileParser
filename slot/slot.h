#pragma once

#include <string>
#include <vector>

class Slot{
private:
    std::string data;
    
public: 
    std::vector<std::string> connectedComponents;
    Slot() {data = "empty";}

    std::string returnData();
    

    int updateData(std::string newData);

    int connectComponent(std::string ComponentName);
    int disconnectComponent(std::string ComponentName);

};
