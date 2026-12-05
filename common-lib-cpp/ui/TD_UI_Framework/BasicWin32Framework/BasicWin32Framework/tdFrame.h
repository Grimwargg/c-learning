#pragma once
#include "tdFrontmostWindow.h"
#include <string>

/*  tdFrame extends tdWindow with features specific to top-level application windows
/   It adds functionality for managing frame decorations (title bars, menus, status bars)
*/

class tdFrame : public tdFrontmostWindow
{
    protected:

        HMENU m_menuBar {};
        // m_toolBar {};
        // m_statusBar {};
    
    public:

        tdFrame();
        tdFrame(tdWindow* parent, const std::string& title, i32 x, i32 y, i32 width, i32 height, i32 windowID);
};

