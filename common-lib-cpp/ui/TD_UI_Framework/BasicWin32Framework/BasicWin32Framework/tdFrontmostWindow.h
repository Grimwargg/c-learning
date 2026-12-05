#pragma once
#include "tdWindow.h"
#include <string>

/*
    tdFrontmostWindow extends tdWindow and introduces data members specific to top-level window
    behaviour, such as state (maximized, minimized) and decorations (title, icon)
*/

#define tdDEF_FRAME_WINDOW_STYLE   WS_SYSMENU | WS_MINIMIZEBOX | WS_MAXIMIZEBOX | WS_CAPTION | WS_CLIPCHILDREN | WS_VISIBLE

class tdFrontmostWindow : public tdWindow
{
    protected:
        
        std::string m_title {};
        HICON m_icon {};
        bool m_isMaximized{};

    public:

        tdFrontmostWindow();
        tdFrontmostWindow(tdWindow* parent, const std::string& title, i32 x, i32 y, i32 width, i32 height, i32 id, i32 windowStyle);

};

