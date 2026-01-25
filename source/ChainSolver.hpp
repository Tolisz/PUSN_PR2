#pragma once 

#include "ChainConfig.hpp"
#include "RectangleObstacle.hpp"

#include <utility>
#include <optional>
#include <glm/vec2.hpp>

class ChainSolver
{
public:

	static std::pair<glm::vec2, glm::vec2> 
	Forward(const float& L1, const float& L2, const ChainConfig& configuration);

	static std::optional<std::pair<ChainConfig, ChainConfig>>
	Inverse(const float& L1, const float& L2, const glm::vec2& point);

	static bool
	ObstacleIntersection(const float& L1, const float& L2, const ChainConfig& chain, const RectangleObstacle& obstacle);
};
