#pragma once 

#include "FrameBuffer.hpp"

class Scene
{
public:

	Scene();
	~Scene();

	FrameBuffer& GetFrameBuffer();

	void Render();

private:

	void RenderInternal();

private:

	FrameBuffer m_FrameBuffer;
};
