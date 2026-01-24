#pragma once 

#include "WindowBase.hpp"
#include "Scene.hpp"
#include "Context.hpp"

#include <imgui.h>
#include <string>
#include <memory>

class WindowMain : public WindowBase
{
public:
	WindowMain();
	~WindowMain() = default;

protected:
	virtual void Render(double deltaTime) override;
	virtual void RenderGUI(double deltaTime) override;

	void GUI_Windows();
	void GUI_UpdateDockingSpace(ImVec2 region);
	void GUI_UpdateSceneSize();
	void GUI_ShowRenderedScene();
	void GUI_Viewport();
	void GUI_Parameters();

	bool GetUpdateDocking();
	void SetUpdateDocking(bool updateDocking);

private:

	static WindowMain& GetWindow(GLFWwindow* window);
	static void GLFW_CursorPosCallback(GLFWwindow* window, double xpos, double ypos);

private:

	static const std::string cs_DockingSpaceName;
	static const std::string cs_ViewportWindowName;
	static const std::string cs_ParametersWindowName;

	ImGuiID m_DockingSpace = 0;
	bool b_UpdateDocking = true;

	bool b_ViewportHovered;
	ImVec2 m_ViewportPosition;

	std::unique_ptr<Scene> m_Scene;
	std::shared_ptr<Context> m_Context;
};
