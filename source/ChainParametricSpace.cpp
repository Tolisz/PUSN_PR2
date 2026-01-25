#include "ChainParametricSpace.hpp"

#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>

#include <queue>
#include <iostream>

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
	return m_Space[a1 * SPACE_SIZE + a2];
}

const std::uint16_t& ChainParametricSpace::operator()(const int a1, const int a2) const
{
	return m_Space[a1 * SPACE_SIZE + a2];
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
	m_SpaceShader.set1i("PathLength", m_ChainPath.has_value() ? m_ChainPath->size() : 1);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, m_SpaceTexture);

	glBindVertexArray(m_dummyVAO);
	glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
	glBindVertexArray(0);
	
	m_FrameBuffer.Unbind();
}

void ChainParametricSpace::UpdateSpace(const float& L1, const float& L2, const std::list<RectangleObstacle>& obstacles)
{
	m_ChainPath = std::nullopt;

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
	int sX = static_cast<int>(glm::degrees(start.a1)) % SPACE_SIZE;
    int sY = static_cast<int>(glm::degrees(start.a2)) % SPACE_SIZE;
    int eX = static_cast<int>(glm::degrees(end.a1))   % SPACE_SIZE;
    int eY = static_cast<int>(glm::degrees(end.a2))   % SPACE_SIZE;

	std::vector<int> parent(m_Space.size(), -1);
    std::vector<int> distance(m_Space.size(), 0);
    std::queue<std::pair<int, int>> q;

	q.push({sX, sY});
	parent[sY * SPACE_SIZE + sX] = sY * SPACE_SIZE + sX; 
    distance[sY * SPACE_SIZE + sX] = 1;
	
	bool found = false;
    const int dx[] = {0, 0, 1, -1};
    const int dy[] = {1, -1, 0, 0};
	
	while (!q.empty()) {
        auto [currX, currY] = q.front();
        q.pop();

        int currIdx = currY * SPACE_SIZE + currX;

        if (currX == eX && currY == eY) 
		{
            found = true;
            break; 
        }

        for (int i = 0; i < 4; ++i) 
		{
            int nX = (currX + dx[i] + SPACE_SIZE) % SPACE_SIZE;
            int nY = (currY + dy[i] + SPACE_SIZE) % SPACE_SIZE;
            int nIdx = nY * SPACE_SIZE + nX;

            if ((*this)(nX, nY) == mark_availableConfiguration && parent[nIdx] == -1) 
			{
                parent[nIdx] = currIdx;
                distance[nIdx] = distance[currIdx] + 1;
                
                (*this)(nX, nY) = static_cast<std::uint16_t>(distance[nIdx]);
                
                q.push({nX, nY});
            }
        }
    }

	if (found) 
	{
		std::list<ChainConfig> foundPath;

        int cX = eX;
        int cY = eY;

        while (true) 
		{
			(*this)(cX, cY) = mark_path;
            foundPath.push_front({glm::radians((float)cX), glm::radians((float)cY)});
            
			if (cX == sX && cY == sY) 
			{
				break;
			} 

            int pIdx = parent[cY * SPACE_SIZE + cX];
            cX = pIdx % SPACE_SIZE;
            cY = pIdx / SPACE_SIZE;
        }

		// Add start and end for interpolation smootheness
		foundPath.push_front(start);
		foundPath.push_back(end);

		m_ChainPath = std::move(foundPath);

		// Move data to GPU
		UpdateSpaceTexture();
		RenderToFrameBuffer();
    }
	else 
	{
		std::cout << "CHAIN PATH is not found" << std::endl;
		m_ChainPath = std::nullopt;
		return;
	}
}

bool ChainParametricSpace::PathFound()
{
	return m_ChainPath.has_value();
}

ChainConfig ChainParametricSpace::InterpolateFoundPath(const float& t)
{
	if (!m_ChainPath.has_value()) 
	{
		return {};
	}

	if (m_ChainPath->size() == 1 || t <= 0.0f) 
	{
		return m_ChainPath->front();
	}

    if (t >= 1.0f) 
	{
		return m_ChainPath->back();
	} 

	float floatIdx = t * (m_ChainPath->size() - 1);
    size_t index = static_cast<size_t>(floatIdx);
    float localT = floatIdx - index; // fractional part [0, 1]

    auto it = m_ChainPath->begin();
    std::advance(it, index);
    ChainConfig p1 = *it;
    ChainConfig p2 = *(++it);

    auto lerpAngle = [](float a, float b, float weight) {
        float diff = b - a;
        while (diff < -glm::pi<float>()) diff += glm::two_pi<float>();
        while (diff >  glm::pi<float>()) diff -= glm::two_pi<float>();
        
        float result = a + diff * weight;

        while (result < 0) result += glm::two_pi<float>();
        while (result >= glm::two_pi<float>()) result -= glm::two_pi<float>();
        
        return result;
    };
	
    ChainConfig result;
    result.a1 = lerpAngle(p1.a1, p2.a1, localT);
    result.a2 = lerpAngle(p1.a2, p2.a2, localT);

    return result;
}