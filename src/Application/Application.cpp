#include <iostream>
#include <glad/glad.h>
#include "wrapper/checkError.h"
#include "Application/Application.h"

Application *Application::mInstance{nullptr};
Application::Application(){}
Application::~Application(){}

Application *Application::getInstance()
{
    if(mInstance == nullptr)
        mInstance = new Application;
    return mInstance;
}

GLFWwindow *Application::getWindow() { return mWindow; }

bool Application::init(const unsigned short &width, const unsigned short &height)
{
    mWidth = width;
    mHeight = height;

    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    mWindow = glfwCreateWindow(mWidth, mHeight, "Vanilla FriendGL", NULL, NULL);
    if(mWindow == nullptr)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return false;
    }
    glfwMakeContextCurrent(mWindow);

    if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        glfwTerminate();
        return false;
    }

    GL_CALL(glViewport(0, 0, mWidth, mHeight));

    glfwSetWindowUserPointer(mWindow,this);

    glfwSetFramebufferSizeCallback(mWindow, _framebufferSizeCallback);
    glfwSetKeyCallback(mWindow, _keyCallback);

    return true;
}

bool Application::update()
{
    glfwSwapBuffers(mWindow);
    glfwPollEvents();
    return !glfwWindowShouldClose(mWindow);
}

void Application::destroy()
{
    glfwTerminate();
}

void Application::setFramebufferSizeCallback(framebufferSizePtr ptr)
{
    mFramebufferSizeCallback = ptr;
}

void Application::setKeyCallback(keyPtr ptr)
{
    mKeyCallback = ptr;
}

void Application::_framebufferSizeCallback(GLFWwindow *window, int width, int height)
{
    Application *self = (Application *)glfwGetWindowUserPointer(window);
    if(self->mFramebufferSizeCallback != nullptr)
        self->mFramebufferSizeCallback(width, height);
}

void Application::_keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    Application *self = (Application *)glfwGetWindowUserPointer(window);
    if(self->mKeyCallback != nullptr)
        self->mKeyCallback(key,action,mods);
}