#pragma once
#include "defines.h"
#include <unordered_map>
#include <string>

// this class manages all window classes that are registered

class WindowClassMgr
{
    private:

        std::unordered_map<std::string, std::string> m_registeredWindowClasses;

        // private constructor to prevent intantiation outside the class
        WindowClassMgr() = default;

        // Prevent copy, move and assignment constructors
        WindowClassMgr(const WindowClassMgr&) = delete;
        WindowClassMgr(WindowClassMgr&&) = delete;
        WindowClassMgr& operator=(const WindowClassMgr&) = delete;
        WindowClassMgr& operator=(WindowClassMgr&&) = delete;

    public:

        // Singleton access method
        static WindowClassMgr& getInstance();

        // Registers a window class and returns its name
        const std::string& GetRegisteredClassName(const std::string& className, i32 backgroundColor);
};

