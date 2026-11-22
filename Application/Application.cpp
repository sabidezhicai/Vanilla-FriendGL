#include <iostream>
#include <glad/glad.h>
#include "wrapper/checkError.h"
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

bool Application::init(const unsigned short &width, const unsigned short &height)
{
    mWidth = width;
    mHeight = height;

    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    mWindow = glfwCreateWindow(mWidth, mHeight, "OpenGL", NULL, NULL);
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