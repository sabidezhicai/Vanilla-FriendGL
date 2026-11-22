#pragma once

#include <GLFW/glfw3.h>

#define App Application::getInstance()

class Application
{
public:
    ~Application();
    static Application *getInstance();

    bool init(const unsigned short &width, const unsigned short &height);
    bool update();
    void destroy();

private:
    Application();
    static Application *mInstance;

    unsigned short mWidth{0};
    unsigned short mHeight{0};
    GLFWwindow *mWindow{nullptr};
};