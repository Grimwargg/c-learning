#include "tdFrame.h"
#include <iostream>

tdFrame::tdFrame()
{
    std::cout << "tdFrame constructor called!\n";
}

tdFrame::tdFrame(tdWindow* parent, const std::string& title, i32 x, i32 y, i32 width, i32 height, i32 windowID)
    : tdFrontmostWindow { parent, title, x, y, width, height, windowID, tdDEF_FRAME_WINDOW_STYLE}
{
    std::cout << "tdFrame constructor2 called!\n";

    // set background
}