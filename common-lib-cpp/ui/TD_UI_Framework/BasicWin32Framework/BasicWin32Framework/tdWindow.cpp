#include "tdWindow.h"
#include "WindowClassMgr.h"
#include <iostream>


tdWindow::tdWindow()
{
    std::cout << "tdWindow constructor called!\n";
}

tdWindow::tdWindow(tdWindow* parent, i32 x, i32 y, i32 width, i32 height, i32 windowID, i32 windowStyle)
    : m_xPos{x}, m_yPos{y}
    , m_width{width}, m_height{height}
    , m_windowStyle{windowStyle}
{
    // generate new id if user doesn't specify one
    
    if (windowID == tdID_ANY)
    {
        // generate an id automatically
    }
    else
    {
        m_windowId = windowID;    // use user specified id
    }


    if (parent) m_parent = parent;

}

bool tdWindow::Create(const std::string& windowClass, const std::string& title)
{
    if (m_windowHandle)
    {
        MessageBoxA(nullptr, "Window can't be recreated!", "Error", MB_ICONERROR);
        return false;
    }
    else
    {

        // Create the window using provided windowClass
        m_windowHandle = CreateWindowExA(0, windowClass.c_str(), title.c_str(), m_windowStyle,
                                         m_xPos, m_yPos, m_width, m_height,
                                         nullptr, nullptr, GetModuleHandleA(nullptr), nullptr);
        if (!m_windowHandle)
        {
            MessageBoxA(nullptr, "Failed to create window!", "Error", MB_ICONERROR);
            return false;
        }
    }
    
    return false;
}
