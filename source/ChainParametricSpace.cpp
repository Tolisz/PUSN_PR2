#include "ChainParametricSpace.hpp"

#include <glm/glm.hpp>

ChainParametricSpace::ChainParametricSpace():
	m_FrameBuffer(SPACE_SIZE, SPACE_SIZE)
{
	CreateSpaceTexture();
	
	m_SpaceShader.AttachShaderFromFile("./shaders/parametricSpace.vert", GL_VERTEX_SHADER);
	m_SpaceShader.AttachShaderFromFile("./shaders/parametricSpace.frag", GL_FRAGMENT_SHADER);
	m_SpaceShader.Link();

	glCreateVertexArrays(1, &m_dummyVAO);
}

ChainParametricSpace::~ChainParametricSpace()
{
	glDeleteTextures(1, &m_SpaceTexture);
	glDeleteVertexArrays(1, &m_dummyVAO);
}

std::uint16_t& ChainParametricSpace::operator()(const int a1, const int a2)
{
	return m_Space[(SPACE_SIZE-1 - a1) * SPACE_SIZE + a2];
}

const std::uint16_t& ChainParametricSpace::operator()(const int a1, const int a2) const
{
	return m_Space[(SPACE_SIZE-1 - a1) * SPACE_SIZE + a2];
}

int ChainParametricSpace::GetSpaceSize() const
{
	return SPACE_SIZE;
}

GLuint ChainParametricSpace::GetTexture() const
{
	return m_FrameBuffer.GetColorTexture();
}

void ChainParametricSpace::CreateSpaceTexture()
{
	glGenTextures(1, &m_SpaceTexture);
	glBindTexture(GL_TEXTURE_2D, m_SpaceTexture);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_R16UI, SPACE_SIZE, SPACE_SIZE, 0, GL_RED_INTEGER, GL_UNSIGNED_SHORT, nullptr);
	glBindTexture(GL_TEXTURE_2D, 0);
}

void ChainParametricSpace::UpdateSpaceTexture()
{
	glTextureSubImage2D(m_SpaceTexture, 0, 0, 0, SPACE_SIZE, SPACE_SIZE, GL_RED_INTEGER, GL_UNSIGNED_SHORT, m_Space.data());
}

void ChainParametricSpace::RenderToFrameBuffer()
{
	m_FrameBuffer.Bind();
	m_SpaceShader.Use();

	m_SpaceShader.set1i("spaceTexture", 0);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, m_SpaceTexture);

	glBindVertexArray(m_dummyVAO);
	glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
	glBindVertexArray(0);
	
	m_FrameBuffer.Unbind();
}

void ChainParametricSpace::UpdateSpace(const float& L1, const float& L2, const std::list<RectangleObstacle>& obstacles)
{
	// Update m_Space 
	for (int a1 = 0; a1 < SPACE_SIZE; ++a1)
	{
		for (int a2 = 0; a2 < SPACE_SIZE; ++a2)
		{
			// Mark as an available configuration
			(*this)(a1, a2) = mark_availableConfiguration;

			ChainConfig config;
			config.a1 = glm::radians(static_cast<float>(a1));
			config.a2 = glm::radians(static_cast<float>(a2));

			for (const auto& obstacle : obstacles)
			{
				if (ChainSolver::ObstacleIntersection(L1, L2, config, obstacle))
				{
					(*this)(a1, a2) = mark_obstacle;
					break;
				}
			}
		}
	}
	
	// Move data to GPU
	UpdateSpaceTexture();
	RenderToFrameBuffer();
}

void ChainParametricSpace::FindPath(const ChainConfig& start, const ChainConfig& end)
{
	int start_a1 = glm::degrees(start.a1);
	int start_a2 = glm::degrees(start.a2);

	int end_a1 = glm::degrees(end.a1);
	int end_a2 = glm::degrees(end.a2);


}

ChainConfig ChainParametricSpace::InterpolateFoundPath(const float& t)
{
	return {};
}