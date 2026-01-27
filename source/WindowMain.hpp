#pragma once 

#include "WindowBase.hpp"
#include "Scene.hpp"
#include "Context.hpp"
#include "IconsSet.hpp"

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
	static void GLFW_MouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
	static void GLFW_ScrollCallback(GLFWwindow* window, double xoffset, double yoffset);
	
private:

	void CheckDefinedChainsToRemove(const RectangleObstacle& obstacle);
	void SetCornerPostion(const glm::vec2& screenPos);

private:

	static const std::string cs_DockingSpaceName;
	static const std::string cs_ViewportWindowName;
	static const std::string cs_ParametersWindowName;

	ImGuiID m_DockingSpace = 0;
	bool b_UpdateDocking = true;

	bool b_ViewportHovered = false;
	ImVec2 m_ViewportPosition;

	IconsSet m_IconsSet;

	std::unique_ptr<Scene> m_Scene;
	std::shared_ptr<Context> m_Context;
};
