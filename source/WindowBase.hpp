#pragma once 

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

struct ImGuiContext;

class WindowBase
{
public:
	WindowBase(const char* title) : WindowBase(1280, 720, title) {}
	WindowBase(int width, int height, const char* title);
	virtual ~WindowBase();

	void MakeCurrent();
	void RunLoop();

protected:
	virtual void Render(double deltaTime) = 0;
	virtual void RenderGUI(double deltaTime) = 0;

private:
	virtual void UpdateDeltaTime();

	void SetWindowPosToScreenCenter();

protected:

	GLFWwindow* m_window = nullptr;
	ImGuiContext* m_gui_context = nullptr;

private:
	double m_timeCurrent = 0;
	double m_timeLast = 0;
	double m_timeDelta = 0;
};
