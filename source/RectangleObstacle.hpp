#pragma once 

#include <optional>

#include <glm/vec2.hpp>

struct RectangleObstacle
{
	glm::vec2 start;	// Top Left corner of the rectangle
	glm::vec2 end;		// Bottom Right corner of the rectangle 
};

using obstacle_opt = std::optional<RectangleObstacle>;
