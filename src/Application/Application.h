#pragma once

#include <GLFW/glfw3.h>

#define App Application::getInstance()

typedef void(*framebufferSizePtr)(int width, int height);
typedef void (*keyPtr)(int key, int action, int mods);

class Application
{
public:
    ~Application();
    static Application *getInstance();
    GLFWwindow *getWindow();

    bool init(const unsigned short &width, const unsigned short &height);
    bool update();
    void destroy();

    void setFramebufferSizeCallback(framebufferSizePtr ptr);
    void setKeyCallback(keyPtr ptr);

private:
    static void _framebufferSizeCallback(GLFWwindow *window, int width, int height);
    static void _keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);

private:
    Application();
    static Application *mInstance;

    unsigned short mWidth{0};
    unsigned short mHeight{0};
    GLFWwindow *mWindow{nullptr};

    framebufferSizePtr mFramebufferSizeCallback{nullptr};
    keyPtr mKeyCallback{nullptr};
};