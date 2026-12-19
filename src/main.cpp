#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <iostream>

#include "Application/Application.h"
#include "Application/ImGuiLayer.h"
#include "Shader/Shader.h"
#include "Texture/Texture2D.h"
#include "wrapper/checkError.h"

#include "config.h"

void onReSize(int width, int height) { GL_CALL(glViewport(0, 0, width, height)); }
void onKey(int key, int action, int mods);

int main()
{   
    if(!App->init(800,600))
        return -1;

    App->setFramebufferSizeCallback(onReSize);
    App->setKeyCallback(onKey);

    if(!ImGuiLayer->OnAttach(App->getWindow()))
        std::cout << "GUI initialization failed" << std::endl;

    #pragma region vertexConfig
        float vertices[] = {
        //     ---- 位置 ----       ---- 颜色 ----     - 纹理坐标 -
             0.5f,  0.5f, 0.0f,   1.0f, 0.0f, 0.0f,   1.0f, 1.0f,   // 右上
             0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f,   // 右下
            -0.5f, -0.5f, 0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f,   // 左下
            -0.5f,  0.5f, 0.0f,   1.0f, 1.0f, 0.0f,   0.0f, 1.0f    // 左上
        };

        unsigned int indices[] = 
        {
            0,1,2,3,2,0
        };

        unsigned int VBO, VAO, EBO;
        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);
        glGenBuffers(1, &EBO);
        // bind the Vertex Array Object first, then bind and set vertex buffer(s), and then configure vertex attributes(s).
        glBindVertexArray(VAO);

        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

        // position attribute
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
        // color attribute
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);

        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
        glEnableVertexAttribArray(2);

        glBindVertexArray(0);
#pragma endregion

    {
        Shader vfShaderpg(SHADER_PATH"/shader.vsh", SHADER_PATH"/shader.fsh");

        Texture2D tex1(TEXTURE_PATH"/container.jpg",0);
        tex1.setTexAttrib(GL_CLAMP_TO_EDGE, GL_CLAMP_TO_EDGE, GL_LINEAR, GL_LINEAR);
        Texture2D tex2(TEXTURE_PATH"/awesomeface.png",1);
        tex2.setTexAttrib(GL_MIRRORED_REPEAT, GL_MIRRORED_REPEAT, GL_LINEAR, GL_LINEAR);

        vfShaderpg.useShader();
        vfShaderpg.setInt("texture1", 0);
        vfShaderpg.setInt("texture2", 1);

        float mixLevel = 0.0f;

        while(App->update())
        {
            GL_CALL(glClearColor(0.2f, 0.3f, 0.3f, 1.0f));
            GL_CALL(glClear(GL_COLOR_BUFFER_BIT));

            if(ImGuiLayer->isReady())
            {
                ImGuiLayer->beginFrame();

                ImGui::Begin("GUI");
                ImGui::SliderFloat("float", &mixLevel, 0.0f, 1.0f);
                ImGui::End();
            }

            vfShaderpg.useShader();

            vfShaderpg.setFloat("mixLevel", mixLevel);

            GL_CALL(glBindVertexArray(VAO));
            GL_CALL(glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0));
            GL_CALL(glBindVertexArray(0));

            if(ImGuiLayer->isReady())
                ImGuiLayer->endFrame();
        }
    }
    ImGuiLayer->OnDetach();
    App->destroy();
    return 0;
}

void onKey(int key, int action, int mods)
{
    if(key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(App->getWindow(), true);
}