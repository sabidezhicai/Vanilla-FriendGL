#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "wrapper/checkError.h"
#include "Application/Application.h"
#include "Shader/Shader.h"
#include "config.h"

void onReSize(int width, int height) { GL_CALL(glViewport(0, 0, width, height)); }
void onKey(int key, int action, int mods);

int main()
{   
    if(!App->init(800,600))
        return -1;

    App->setFramebufferSizeCallback(onReSize);
    App->setKeyCallback(onKey);

    Shader vfShaderpg(SHADER_PATH"/vertex.glsl", SHADER_PATH"/fragment.glsl");

    #pragma region vertexConfig
        float vertices[] = {
            // positions         // colors
            0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f,  // bottom right
            -0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f, // bottom left
            0.0f, 0.5f, 0.0f, 0.0f, 0.0f, 1.0f    // top
        };

        unsigned int VBO, VAO;
        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);
        // bind the Vertex Array Object first, then bind and set vertex buffer(s), and then configure vertex attributes(s).
        glBindVertexArray(VAO);

        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

        // position attribute
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
        // color attribute
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);

        glBindVertexArray(0);
#pragma endregion

    while(App->update())
    {
        GL_CALL(glClearColor(0.2f, 0.3f, 0.3f, 1.0f));
        GL_CALL(glClear(GL_COLOR_BUFFER_BIT));

        vfShaderpg.useShader();
        GL_CALL(glBindVertexArray(VAO));
        GL_CALL(glDrawArrays(GL_TRIANGLES, 0, 3));
        GL_CALL(glBindVertexArray(0));
    }
    App->destroy();
    return 0;
}

void onKey(int key, int action, int mods)
{
    if(key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(App->getWindow(), true);
}