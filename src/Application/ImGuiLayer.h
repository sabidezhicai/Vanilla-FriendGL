#pragma once

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#define ImGuiLayer EncapGUI::getGuiInstance()

class GLFWwindow;

class EncapGUI
{
public:
    ~EncapGUI();
    static EncapGUI *getGuiInstance();

    bool OnAttach(GLFWwindow *window);
    void OnDetach();
    void beginFrame();
    void endFrame();

    bool isReady() const noexcept { return mInitialized; }

private:
    EncapGUI();
    static EncapGUI *mGuiInstance;

    bool mInitialized{false};
};

