#include "WindowBase.hpp"

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include <glad/glad.h>
#include <iostream>

WindowBase::WindowBase(int width, int height, const char* title)
{
	// Create a GLFW window
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
	
	m_window = glfwCreateWindow(width, height, title, NULL, NULL);
	if (!m_window)
	{
		return;
	}

	SetWindowPosToScreenCenter();

	// Load GLAD for the window
	MakeCurrent();

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cout << "GLAD initialization failed" << std::endl;
		return;
	}

	// Create an ImGui context for the window
	m_gui_context = ImGui::CreateContext();
	ImGui::SetCurrentContext(m_gui_context);

	ImGuiIO& io = ImGui::GetIO();
	io.IniFilename = NULL;
	io.LogFilename = NULL;
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
	io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
	ImGui::StyleColorsLight();
	
	ImGui_ImplGlfw_InitForOpenGL(m_window, true);
	ImGui_ImplOpenGL3_Init("#version 460");
}

WindowBase::~WindowBase()
{
	// Destroy ImGui context
	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext(m_gui_context);

	// Destroy GLFW window
	glfwDestroyWindow(m_window);
}

void WindowBase::MakeCurrent()
{
	glfwMakeContextCurrent(m_window);
	ImGui::SetCurrentContext(m_gui_context);
}

void WindowBase::RunLoop()
{
	m_timeLast = glfwGetTime();

	while (!glfwWindowShouldClose(m_window))
	{
		UpdateDeltaTime();

		// Render Scene 
		Render(m_timeDelta);

		// Render GUI
		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();

			RenderGUI(m_timeDelta);
		
		ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

		glfwSwapBuffers(m_window);
		glfwPollEvents();
	}
}

void WindowBase::UpdateDeltaTime()
{
	m_timeCurrent = glfwGetTime();
	m_timeDelta = m_timeCurrent - m_timeLast;
	m_timeLast = m_timeCurrent;
}

void WindowBase::SetWindowPosToScreenCenter()
{
	int win_width, win_height;
	glfwGetWindowSize(m_window, &win_width, &win_height);

	int mon_xpos,  mon_ypos,  mon_width,  mon_height;
	glfwGetMonitorWorkarea(glfwGetPrimaryMonitor(), &mon_xpos, &mon_ypos, &mon_width, &mon_height);

	int leftMargin = (mon_width - win_width) / 2;
	int upMargin = (mon_height - win_height) / 2;

	glfwSetWindowPos(m_window, mon_xpos + leftMargin, mon_ypos + upMargin);
}
