#pragma once

#include <GLFW/glfw3.h>

#define App Application::getInstance()

typedef void(*framebufferSizePtr)(int width, int height);

class Application
{
public:
    ~Application();
    static Application *getInstance();

    bool init(const unsigned short &width, const unsigned short &height);
    bool update();
    void destroy();

    void setFramebufferSizeCallback(framebufferSizePtr ptr);

private:
    static void _framebufferSizeCallback(GLFWwindow *window, int width, int height);

private:
    Application();
    static Application *mInstance;

    unsigned short mWidth{0};
    unsigned short mHeight{0};
    GLFWwindow *mWindow{nullptr};

    framebufferSizePtr mFramebufferSizeCallback{nullptr};
};