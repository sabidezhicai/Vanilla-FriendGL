#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "wrapper/checkError.h"
#include "Application/Application.h"

void onReSize(int width, int height) { GL_CALL(glViewport(0, 0, width, height)); }

int main()
{   
    if(!App->init(800,600))
        return -1;

    App->setFramebufferSizeCallback(onReSize);

    while(App->update())
    {
        GL_CALL(glClearColor(0.2f, 0.3f, 0.3f, 1.0f));
        GL_CALL(glClear(GL_COLOR_BUFFER_BIT));
    }
    App->destroy();
    return 0;
}

void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void processInput(GLFWwindow *window)
{
    if(glfwGetKey(window,GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}