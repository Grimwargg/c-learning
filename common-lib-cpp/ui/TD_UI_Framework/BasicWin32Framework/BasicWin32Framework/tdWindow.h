#pragma once
#include "defines.h"
#include "Windows.h"
#include "WindowClassMgr.h"
#include <string_view>

constexpr i32 tdID_ANY = -1;

class tdWindow
{
    protected:

        HWND m_windowHandle {};
        i32 m_windowId {-1};

        tdWindow* m_parent{ nullptr };

        i32 m_windowStyle {};

        i32 m_xPos {};
        i32 m_yPos {};

        i32 m_width {};
        i32 m_height {};

    public:

        tdWindow();
        tdWindow(tdWindow* parent, i32 x, i32 y, i32 width, i32 height, i32 id, i32 windowStyle);
        bool Create(const std::string& windowClass, const std::string& title);
};