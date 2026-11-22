#include "Application.h"

Application *Application::mInstance{nullptr};
Application::Application(){}
Application::~Application(){}

Application *Application::getInstance()
{
    if(mInstance == nullptr)
        mInstance = new Application;
    return mInstance;
}