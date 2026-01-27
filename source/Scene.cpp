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

	m_rectangleShader.AttachShaderFromFile("./shaders/rectangle.vert", GL_VERTEX_SHADER);
	m_rectangleShader.AttachShaderFromFile("./shaders/color.frag", GL_FRAGMENT_SHADER);
	m_rectangleShader.Link();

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
	glClearColor(0.5f, 0.5f, 1.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT);

	float aspect = static_cast<float>(m_FrameBuffer.GetWidth()) / m_FrameBuffer.GetHeight();

	const auto& candidate_first = m_Context->chainCandidates.first;
	const auto& candidate_second = m_Context->chainCandidates.second;
	const auto& chain_start = m_Context->chainConfiguration_start;
	const auto& chain_end = m_Context->chainConfiguration_end;

	m_chainShader.Use();
	m_chainShader.set1f("aspect", aspect);
	m_chainShader.set1f("scaler", m_Scaler);
	m_chainShader.set2fv("chain[0]", {0, 0});

	auto DrawChain = [&](const ChainConfig& config, const glm::vec4& color) 
		{
			auto solution = ChainSolver::Forward(m_Context->L1, m_Context->L2, config);
			m_chainShader.set2fv("chain[1]", solution.first);
			m_chainShader.set2fv("chain[2]", solution.second);
			m_chainShader.set4fv("color", color);

			glBindVertexArray(m_dummyVAO);
			glDrawArrays(GL_LINE_STRIP, 0, 3);
			glBindVertexArray(0);
		};

	// Draw candidates' solutions

	if (m_Context->mode == AppMode::EDIT_START_END_CHAINS)
	{
		glm::vec4 color(0.0f, 0.0f, 0.0f, 1.0f);

		if (m_Context->bSetStartChain)
		{
			color.b = 1.0f;
		}
		else 
		{
			color.r = 1.0f;
		}

		if (m_Context->bChainSolutionFirst)
		{
			if (candidate_first.has_value())
			{
				DrawChain(candidate_first.value(), color);
				color.a = 0.3f;
			}
			if (candidate_second.has_value())
			{
				DrawChain(candidate_second.value(), color);
			}
		}
		else 
		{
			if (candidate_second.has_value())
			{
				DrawChain(candidate_second.value(), color);
				color.a = 0.3f;
			}
			if (candidate_first.has_value())
			{
				DrawChain(candidate_first.value(), color);
			}
		}
	}

	// Draw start and end chain

	glLineWidth(3.0f);	
	if (chain_start.has_value())
	{
		DrawChain(chain_start.value(), color_chainStart);
	}

	if (chain_end.has_value())
	{
		DrawChain(chain_end.value(), color_chainEnd);
	}

	// Draw Animation chain
	
	if (m_Context->mode == AppMode::ANIMATION && 
		m_Context->parametricSpace.PathFound())
	{
		const float& t = m_Context->animationPercent;
		auto config = m_Context->parametricSpace.InterpolateFoundPath(t);
		DrawChain(config, (1 - t) * color_chainStart + t * color_chainEnd);
	}
	
	glLineWidth(1.0f);

	const auto& candidateRectangle = m_Context->obstacleCandidate; 

	m_rectangleShader.Use();
	m_rectangleShader.set1f("aspect", aspect);
	m_rectangleShader.set1f("scaler", m_Scaler);

	auto DrawRectangle = [&](const RectangleObstacle& rect, const glm::vec4& color)
		{
			glm::vec2 rectangleVertices[4] = {
				rect.start,	{rect.start.x, rect.end.y},
				rect.end,	{rect.end.x, rect.start.y},
			};

			m_rectangleShader.set2fv("rectangle", rectangleVertices, 4);
			m_rectangleShader.set4fv("color", color);

			glBindVertexArray(m_dummyVAO);
			glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
			glBindVertexArray(0);
		};

	// Draw candidate rectangle
	if (candidateRectangle.has_value())
	{
		DrawRectangle(candidateRectangle.value(), {1.0f, 0.2f, 1.0f, 1.0f});
	}

	// Draw all obstacles 
	for (const auto& rectangle : m_Context->obstacles)
	{
		DrawRectangle(rectangle, {1.0f, 1.0f, 0.0f, 1.0f});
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

glm::vec2 Scene::Convert_WorldToWindow(const glm::vec2& worldCoordinate)
{
	const float& width = static_cast<float>(m_FrameBuffer.GetWidth());
    const float& height = static_cast<float>(m_FrameBuffer.GetHeight());
    float aspect = width / height;

    float ndcX, ndcY;

    if (aspect > 1.0f)
    {
        ndcX = worldCoordinate.x / (aspect * m_Scaler);
        ndcY = worldCoordinate.y / m_Scaler;
    }
    else 
    {
        ndcX = worldCoordinate.x / m_Scaler;
        ndcY = (worldCoordinate.y * aspect) / m_Scaler;
    }

    float windowX = (ndcX + 1.0f) * (width / 2.0f);
    float windowY = (1.0f - ndcY) * (height / 2.0f);

    return { windowX, windowY };
}