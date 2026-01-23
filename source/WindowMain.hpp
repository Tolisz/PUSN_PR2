#pragma once 

#include "WindowBase.hpp"

#include <imgui.h>

class WindowMain : public WindowBase
{
public:
	WindowMain();
	~WindowMain() = default;

protected:
	virtual void Render(double deltaTime) override;
	virtual void RenderGUI(double deltaTime) override;

private:


};
