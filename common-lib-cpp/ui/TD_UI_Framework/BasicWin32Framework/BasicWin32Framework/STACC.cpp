#include "STACC.h"
#include "tdFrame.h"


STACCApp::STACCApp()
{
}


void STACCApp::onCreate()
{
    tdFrame* myFrame = new tdFrame(nullptr, "Test Frame Window", 100, 100, 800, 600, 1);
}

void STACCApp::onQuit()
{

}