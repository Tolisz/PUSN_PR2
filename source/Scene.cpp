#include "Scene.hpp"

Scene::Scene(std::shared_ptr<Context> context):
	m_FrameBuffer(1, 1),
	m_Context(context)
{
	
}

Scene::~Scene()
{
}

FrameBuffer& Scene::GetFrameBuffer()
{
	return m_FrameBuffer;
}

void Scene::Render()
{
	m_FrameBuffer.Bind();
	RenderInternal();
	m_FrameBuffer.Unbind();
}

void Scene::RenderInternal()
{
	glClearColor(0.5f, 0.6f, 1.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT);


}