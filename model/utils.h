#pragma once
#include <cstdlib>
#include <iomanip>
#include <string>

#ifdef _WIN32
inline void clearScreen() { system("cls"); }
#else
inline void clearScreen() { system("clear"); }
#endif

const int BORDER_WIDTH = 100;
const std::string HORIZONTAL_BORDER(BORDER_WIDTH, '=');
