#include "Application/ImGuiLayer.h"

EncapGUI *EncapGUI::mGuiInstance{nullptr};

EncapGUI *EncapGUI::getGuiInstance()
{
    if(mGuiInstance == nullptr)
        mGuiInstance = new EncapGUI();
    return mGuiInstance;
}

EncapGUI::EncapGUI() {};

EncapGUI::~EncapGUI() {};

bool EncapGUI::OnAttach(GLFWwindow *window)
{   
    if (window == nullptr)
        return false;
    else if(mInitialized == true)
        return mInitialized;

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    (void)io;

    if (!ImGui_ImplGlfw_InitForOpenGL(window, true)) {
        ImGui::DestroyContext();
        return false;
    }

    if (!ImGui_ImplOpenGL3_Init("#version 330 core")) {
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
        return false;
    }

    ImGui::StyleColorsDark();
    mInitialized = true;
    return true;
}

void EncapGUI::OnDetach()
{   
    if (!mInitialized)
        return;

    ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();

    mInitialized = false;
}

void EncapGUI::beginFrame()
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void EncapGUI::endFrame()
{
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}