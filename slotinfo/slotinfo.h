#pragma once

#include <string>
#include <vector>

class Slot{
private:
    std::string data;
    std::vector<std::string> connectedComponents;
    
public: 
    // default constructor puisque certaines classes vont etre generees sans rien
    Slot() : data("") {}
    //constructor
    Slot(std::string v) : data(v) {}

    
    std::string returnData();

    int addData(std::string newData);

    int ConnectComponent(std::string ComponentName);
};
