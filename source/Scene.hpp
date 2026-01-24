#pragma once 

#include "Context.hpp"
#include "FrameBuffer.hpp"

#include <memory>

class Scene
{
public:

	Scene(std::shared_ptr<Context> context);
	~Scene();

	FrameBuffer& GetFrameBuffer();

	void Render();

private:

	void RenderInternal();

private:

	FrameBuffer m_FrameBuffer;
	std::shared_ptr<Context> m_Context;
};
