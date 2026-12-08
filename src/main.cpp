#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "wrapper/checkError.h"
#include "Application/Application.h"
#include "Shader/Shader.h"
#include "config.h"

void onReSize(int width, int height) { GL_CALL(glViewport(0, 0, width, height)); }
void onKey(int key, int action, int mods);
void configVertex(unsigned int &VBO,unsigned int &VAO,unsigned int &EBO);

int main()
{   
    if(!App->init(800,600))
        return -1;

    App->setFramebufferSizeCallback(onReSize);
    App->setKeyCallback(onKey);

    Shader vfShaderpg(SHADER_PATH"/vertex.glsl", SHADER_PATH"/fragment.glsl");

    unsigned VBO, VAO, EBO;
    configVertex(VBO, VAO, EBO);

    while(App->update())
    {
        GL_CALL(glClearColor(0.2f, 0.3f, 0.3f, 1.0f));
        GL_CALL(glClear(GL_COLOR_BUFFER_BIT));

        vfShaderpg.useShader();
        GL_CALL(glBindVertexArray(VAO));
        GL_CALL(glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0));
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

void configVertex(unsigned int &VBO,unsigned int &VAO,unsigned int &EBO)
{
    float vertices[] = {
        0.5f, 0.5f, 0.0f,   // 右上角
        0.5f, -0.5f, 0.0f,  // 右下角
        -0.5f, -0.5f, 0.0f, // 左下角
        -0.5f, 0.5f, 0.0f   // 左上角
    };

    unsigned int indices[] = {
        // 注意索引从0开始! 
        // 此例的索引(0,1,2,3)就是顶点数组vertices的下标，
        // 这样可以由下标代表顶点组合成矩形

        0, 1, 3, // 第一个三角形
        1, 2, 3  // 第二个三角形
    };

    GL_CALL(glGenBuffers(1, &VBO));
    GL_CALL(glGenBuffers(1, &EBO));
    GL_CALL(glGenVertexArrays(1, &VAO));

    GL_CALL(glBindVertexArray(VAO));
    GL_CALL(glBindBuffer(GL_ARRAY_BUFFER, VBO));
    GL_CALL(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO));

    GL_CALL(glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW));
    GL_CALL(glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW));

    GL_CALL(glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0));
    GL_CALL(glEnableVertexAttribArray(0));

    GL_CALL(glBindVertexArray(0));
}