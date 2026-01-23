#include "WindowMain.hpp"

#include <glad/glad.h>

WindowMain::WindowMain() :
    WindowBase(1792, 1008, "PUSN_PR2")
{
    glfwSwapInterval(1); // Enable vsync for the window
    glfwSetWindowUserPointer(m_window, this);
}

void WindowMain::Render(double deltaTime)
{
    glClearColor(0.5f, 0.5f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
}

void WindowMain::RenderGUI(double deltaTime)
{
    //GUI_Windows();

    static bool show_demo_window = false;
    if (show_demo_window)
        ImGui::ShowDemoWindow(&show_demo_window);
}
