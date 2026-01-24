#include "WindowMain.hpp"

#include "ValueGuard.hpp"
#include "ChainSolver.hpp"

#include <iostream>

#include <glad/glad.h>
#include <imgui_internal.h>
#include <imgui_impl_glfw.h>

const std::string WindowMain::cs_DockingSpaceName = "DOCKING";
const std::string WindowMain::cs_ViewportWindowName = "Viewport";
const std::string WindowMain::cs_ParametersWindowName = "Parameters";

WindowMain::WindowMain() :
    WindowBase(1792, 1008, "PUSN_PR2")
{
    glfwSwapInterval(1); // Enable vsync for the window
    glfwSetWindowUserPointer(m_window, this);

    glfwSetCursorPosCallback(m_window, &WindowMain::GLFW_CursorPosCallback);

    m_Context = std::make_shared<Context>();
    m_Scene = std::make_unique<Scene>(m_Context);
}

void WindowMain::Render(double deltaTime)
{
    glClearColor(0.5f, 0.5f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
}

void WindowMain::RenderGUI(double deltaTime)
{
    GUI_Windows();

    static bool show_demo_window = false;
    if (show_demo_window)
        ImGui::ShowDemoWindow(&show_demo_window);
}

void WindowMain::GUI_Windows()
{
    ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoDocking;
    ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->Pos);
    ImGui::SetNextWindowSize(viewport->Size);
    ImGui::SetNextWindowViewport(viewport->ID);

    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));

    window_flags |= ImGuiWindowFlags_NoTitleBar
        | ImGuiWindowFlags_NoCollapse
        | ImGuiWindowFlags_NoResize
        | ImGuiWindowFlags_NoMove
        | ImGuiWindowFlags_NoBringToFrontOnFocus
        | ImGuiWindowFlags_NoNavFocus
        | ImGuiWindowFlags_NoBackground;

    ImGui::Begin(cs_DockingSpaceName.data(), nullptr, window_flags);
    ImGui::PopStyleVar(3);

    ImVec2 dockingRegion = ImGui::GetContentRegionAvail();

    m_DockingSpace = ImGui::GetID(cs_DockingSpaceName.data());
    ImGui::DockSpace(m_DockingSpace, ImVec2(0.0f, 0.0f), ImGuiDockNodeFlags_None);

    auto DefineWindow = [this](const char* name, void (WindowMain::* definition)())
        {
            if (ImGui::Begin(name, nullptr, 0))
            {
                (this->*definition)();
            }
            ImGui::End();
        };

    {
        ValueGuard border(ImGui::GetStyle().WindowBorderSize);
        ValueGuard windowPadding(ImGui::GetStyle().WindowPadding);
        border = 0.0f;
        windowPadding = { 0, 0 };
        
        DefineWindow(cs_ViewportWindowName.c_str(), &WindowMain::GUI_Viewport);
    }

    {
        ValueGuard<float> rounding(ImGui::GetStyle().FrameRounding);
        rounding = 12;
        
        DefineWindow(cs_ParametersWindowName.c_str(), &WindowMain::GUI_Parameters);
    }
    
    if (GetUpdateDocking())
    {
        GUI_UpdateDockingSpace(dockingRegion);
    }

    ImGui::End();
}

void WindowMain::GUI_UpdateDockingSpace(ImVec2 region)
{
    ImGui::DockBuilderAddNode(m_DockingSpace, ImGuiDockNodeFlags_DockSpace);
    ImGui::DockBuilderSetNodeSize(m_DockingSpace, region);

    ImGuiID dock_L, dock_R;
    ImGui::DockBuilderSplitNode(m_DockingSpace, ImGuiDir_Right, 0.3, &dock_R, &dock_L);

    ImGui::DockBuilderDockWindow(cs_ViewportWindowName.data(), dock_L);
    ImGui::DockBuilderDockWindow(cs_ParametersWindowName.data(), dock_R);

    ImGui::DockBuilderFinish(m_DockingSpace);

    SetUpdateDocking(false);
}

void WindowMain::GUI_Viewport()
{
    m_ViewportPosition = ImGui::GetCursorScreenPos();

    GUI_UpdateSceneSize();
    m_Scene->Render();
    GUI_ShowRenderedScene();
}

void WindowMain::GUI_UpdateSceneSize()
{
    ImVec2 currentRenderRegion = ImGui::GetContentRegionAvail();

    if (currentRenderRegion.x <= 0 || currentRenderRegion.y <= 0)
    {
        return;
    }

    auto& FrameBuffer = m_Scene->GetFrameBuffer();

    if (currentRenderRegion.x != FrameBuffer.GetWidth() || currentRenderRegion.y != FrameBuffer.GetHeight())
    {
        int width = static_cast<int>(currentRenderRegion.x);
        int height = static_cast<int>(currentRenderRegion.y);

        FrameBuffer.ChangeDimentions(width, height);
    }
}

void WindowMain::GUI_ShowRenderedScene()
{
    GLuint tex = m_Scene->GetFrameBuffer().GetColorTexture();
    ImVec2 pos = ImGui::GetCursorScreenPos();
    ImVec2 currentRenderRegion = ImGui::GetContentRegionAvail();

    ImGui::GetWindowDrawList()->AddImage(
        tex,
        pos,
        ImVec2(pos.x + currentRenderRegion.x, pos.y + currentRenderRegion.y),
        ImVec2(0, 1),
        ImVec2(1, 0)
    );
}

void WindowMain::GUI_Parameters()
{
    ImGui::SeparatorText("Parameter space");

    ImGui::SeparatorText("Configuration");



    ImGui::SeparatorText("Animation");
}

bool WindowMain::GetUpdateDocking()
{
    return b_UpdateDocking;
}

void WindowMain::SetUpdateDocking(bool updateDocking)
{
    b_UpdateDocking = updateDocking;
}

/* static */
WindowMain& WindowMain::GetWindow(GLFWwindow* window)
{
	WindowMain* myWindow = reinterpret_cast<WindowMain*>(glfwGetWindowUserPointer(window));
	return *myWindow;
}


/* static */ 
void WindowMain::GLFW_CursorPosCallback(GLFWwindow* window, double xpos, double ypos)
{
    ImGui_ImplGlfw_CursorPosCallback(window, xpos, ypos);

    WindowMain& w = GetWindow(window);

    float x = static_cast<float>(xpos);
    float y = static_cast<float>(ypos);

    glm::vec2 relativeMousePos = { x - w.m_ViewportPosition.x, y - w.m_ViewportPosition.y};
    glm::vec2 scenePos = w.m_Scene->Convert_WindowToWorld(relativeMousePos);

    auto chains = ChainSolver::Inverse(w.m_Context->L1, w.m_Context->L2, scenePos);

    if (chains.has_value())
    {
        w.m_Context->chainCandidates.first = chains.value().first;
        w.m_Context->chainCandidates.second = chains.value().second;
    }
    else 
    {
        w.m_Context->chainCandidates.first = std::nullopt;
        w.m_Context->chainCandidates.second = std::nullopt;
    }
}