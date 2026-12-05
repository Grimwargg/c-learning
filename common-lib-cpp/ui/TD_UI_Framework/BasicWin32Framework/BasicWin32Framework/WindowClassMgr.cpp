#include "WindowClassMgr.h"
#include <Windows.h>

WindowClassMgr& WindowClassMgr::getInstance()
{
    static WindowClassMgr instance;     // lazy initialization of the singleton
    return instance;
}

const std::string& WindowClassMgr::GetRegisteredClassName(const std::string& className, i32 backgroundColor)
{
    // check if the class is already registered

    auto it = m_registeredWindowClasses.find(className);
    if (it != m_registeredWindowClasses.end())
    {
        return it->second;
    }

    // register the class

    WNDCLASSA windowClass = {};

    windowClass.lpfnWndProc = ::DefWindowProcA;
    windowClass.hInstance = ::GetModuleHandleA(nullptr);
    windowClass.hCursor = ::LoadCursor(nullptr, IDC_ARROW);
    windowClass.hbrBackground = (HBRUSH)(UINT_PTR)(backgroundColor + 1);
    windowClass.style = CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS;
    windowClass.lpszClassName = className.c_str();

    // register the class with Windows

    if (!RegisterClassA(&windowClass))
    {
        MessageBoxA(nullptr, "Failed to register window class!", "Error", MB_ICONERROR);
        exit(EXIT_FAILURE);
    }

    // Store the class name in the map
    m_registeredWindowClasses[className] = className;

    // Return the registered class name
    return m_registeredWindowClasses[className];

}
