#pragma once

#include <filesystem>
#include "../breadboard/breadboard.h"

int newProject(std::string dir);

int updateFile(BreadBoard& current, std::string filepath);

int loadFile(BreadBoard& current, std::string filepath);

