#include "tdFrontmostWindow.h"
#include <iostream>

tdFrontmostWindow::tdFrontmostWindow()
{
    std::cout << "tdFrontmostWindow constructor called!\n";
}


tdFrontmostWindow::tdFrontmostWindow(tdWindow* parent, const std::string& title, i32 x, i32 y, i32 width, i32 height, i32 windowID, i32 windowStyle)
    : tdWindow(parent, x, y, width, height, windowID, windowStyle)
    , m_title { title }
{
    
    if (windowStyle & tdDEF_FRAME_WINDOW_STYLE)
    {
        // Get or register the class name using the WindowClassMgr singleton
        const std::string& className = WindowClassMgr::getInstance().GetRegisteredClassName("tdFrameWindow", COLOR_BTNFACE);

        // Create the window using the registered class name

        tdWindow::Create(className, m_title);
    }
    else
    {
        MessageBoxA(nullptr, "Window can't be recreated. Window style unknown!", "Error", MB_ICONERROR);
        exit(EXIT_FAILURE);
    }

}
