#include <iostream>
#include <array>

#include "logger.h"


void consoleWrite(const char* message, const LogLevels level)
{
    
    constexpr std::array colors {
                                    "\033[31m",       // Red
                                    "\033[38;5;208m", // 38 - set FG color, 5 - use 256 color mode, 208 - idx of orange clr in the clr palete
                                    "\033[33m",       // Yellow
                                    "\033[32m",       // Green
                                    "\033[34m",       // Blue
                                    "\033[36m",       // Cyan
                                    "\033[0m"         // Reset (Default color) 
                                };

    std::cout << ' ' << colors[level] << message << colors.back();

}