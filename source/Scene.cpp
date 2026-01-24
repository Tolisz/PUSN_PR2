#include "Scene.hpp"

#include "ChainSolver.hpp"

#include <iostream>

Scene::Scene(std::shared_ptr<Context> context):
	m_FrameBuffer(1, 1),
	m_Context(context)
{
	SetScaler(3.0f);

	m_chainShader.AttachShaderFromFile("./shaders/chain.vert", GL_VERTEX_SHADER);
	m_chainShader.AttachShaderFromFile("./shaders/color.frag", GL_FRAGMENT_SHADER);
	m_chainShader.Link();

	glGenVertexArrays(1, &m_dummyVAO);
}

Scene::~Scene()
{
	glDeleteVertexArrays(1, &m_dummyVAO);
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

	float aspect = static_cast<float>(m_FrameBuffer.GetWidth()) / m_FrameBuffer.GetHeight();

	const auto& candidate1 = m_Context->chainCandidates.first;
	const auto& candidate2 = m_Context->chainCandidates.second;

	m_chainShader.Use();
	m_chainShader.set1f("aspect", aspect);
	m_chainShader.set1f("scaler", m_Scaler);
	m_chainShader.set2fv("chain[0]", {0, 0});

	if (candidate1.has_value())
	{
		ChainConfig config = candidate1.value();
		auto solution = ChainSolver::Forward(m_Context->L1, m_Context->L2, config);
		m_chainShader.set2fv("chain[1]", solution.first);
		m_chainShader.set2fv("chain[2]", solution.second);

		glBindVertexArray(m_dummyVAO);
		glDrawArrays(GL_LINE_STRIP, 0, 3);
		glBindVertexArray(0);
	}
	
	if (candidate2.has_value())
	{
		ChainConfig config = candidate2.value();
		auto solution = ChainSolver::Forward(m_Context->L1, m_Context->L2, config);
		m_chainShader.set2fv("chain[1]", solution.first);
		m_chainShader.set2fv("chain[2]", solution.second);

		glBindVertexArray(m_dummyVAO);
		glDrawArrays(GL_LINE_STRIP, 0, 3);
		glBindVertexArray(0);
	}
}

const float& Scene::GetScaler()
{
	return m_Scaler;
}

void Scene::SetScaler(const float& scaler)
{
	m_Scaler = scaler;
}

glm::vec2 Scene::Convert_WindowToWorld(const glm::vec2& windowCoordinate)
{
	const float& width = m_FrameBuffer.GetWidth();
	const float& height = m_FrameBuffer.GetHeight();

	float ndcX = (2.0f * windowCoordinate.x) / width - 1.0f;
	float ndcY = 1.0f - (2.0f * windowCoordinate.y) / height;
	
	float aspect = width / height;

	if (aspect > 1.0f)
	{
		// X should be wider than Y
		return {aspect * m_Scaler * ndcX, m_Scaler * ndcY};
	}
	else 
	{
		// Y should be wider than X
		return {m_Scaler * ndcX, (m_Scaler * ndcY) / aspect};
	}
}

// glm::vec2 Scene::Convert_WorldToWindow(glm::vec2 worldCoordinate)
// {

// }