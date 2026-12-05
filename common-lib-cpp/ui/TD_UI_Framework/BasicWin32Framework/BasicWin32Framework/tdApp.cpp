
#include "tdApp.h"
#include <Windows.h>
#include <iostream>

tdApp::tdApp()
{
    std::cout << "tdApp constructor called!\n";
}

void tdApp::run()
{

    onCreate();

    MSG message {};
    int msgResult {};

    while (m_isRunning)
    {
        msgResult = GetMessageA(&message, nullptr, 0, 0);
        
        if (msgResult > 0)
        {
            TranslateMessage(&message); // translates virtual-key messages into character messages
            DispatchMessageA(&message); // dispatch message to the window procedure
        }
        else
        {
            // handle error message and possibly exit
            m_isRunning = false;
            break;
        }
    }

    onQuit();

}