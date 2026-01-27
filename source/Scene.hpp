#pragma once 

#include "Context.hpp"
#include "FrameBuffer.hpp"
#include "Shader.hpp"

#include <memory>
#include <glm/glm.hpp>

class Scene
{
public:

	Scene(std::shared_ptr<Context> context);
	~Scene();

	FrameBuffer& GetFrameBuffer();

	void Render();

	const float& GetScaler();
	void SetScaler(const float& scaler);

	glm::vec2 Convert_WindowToWorld(const glm::vec2& windowCoordinate);
	glm::vec2 Convert_WorldToWindow(const glm::vec2& worldCoordinate);

private:

	void RenderInternal();

	void UpdateProjectionMatrix();

private:

	FrameBuffer m_FrameBuffer;
	std::shared_ptr<Context> m_Context;

	float m_Scaler;

	GLuint m_dummyVAO;
	Shader m_chainShader;
	Shader m_rectangleShader;

	const glm::vec4 color_chainStart = {0.0f, 0.0f, 1.0f, 1.0f};
	const glm::vec4 color_chainEnd = {1.0f, 0.0f, 0.0f, 1.0f};
};
