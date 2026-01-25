#include "ChainSolver.hpp"

#include <numbers>
#include <cmath>

/* static */ std::pair<glm::vec2, glm::vec2> 
ChainSolver::Forward(const float& L1, const float& L2, const ChainConfig& configuration)
{
	glm::vec2 p1, p2;

	p1.x = L1 * std::cosf(configuration.a1);
	p1.y = L1 * std::sinf(configuration.a1);

	float a12 = configuration.a1 + configuration.a2;

	p2.x = p1.x + L2 * std::cosf(a12);
	p2.y = p1.y + L2 * std::sinf(a12);

	return {p1, p2};
}

/* static */ std::optional<std::pair<ChainConfig, ChainConfig>> 
ChainSolver::Inverse(const float& L1, const float& L2, const glm::vec2& point)
{
	const float& x = point.x;
	const float& y = point.y;

	float norm_square = x * x + y * y;
	float norm = std::sqrtf(norm_square);

	// Check if point is reachable based on links' lengths
	if (norm < std::abs(L1 - L2) || (L1 + L2) < norm)
	{
		return std::nullopt;
	}

	ChainConfig config_1, config_2;

	// Compute a2 angles
	// Second angle is negative, so we should move it into a [0, 360) range
	float D = (norm_square - L1 * L1 - L2 * L2) / (2 * L1 * L2);
	config_1.a2 = + std::acosf(D);
	config_2.a2 = 2.0f * std::numbers::pi_v<float> - std::acosf(D); 

	// Compute a1 angles
	float phi = std::atan2f(y, x);
	float cos_gamma = (L1 * L1 + norm_square - L2 * L2) / (2 * L1 * norm);
	float gamma = std::acosf(cos_gamma);
	config_1.a1 = phi - gamma;
	config_2.a1 = phi + gamma;

	if (config_1.a1 < 0.0f) 
	{
		config_1.a1 += 2.0f * std::numbers::pi_v<float>;
	}

	if (config_2.a1 < 0.0f) 
	{
		config_2.a1 += 2.0f * std::numbers::pi_v<float>;
	}

	// Returned angles are always in [0, 360)
	return { { config_1, config_2 } };
}

/* static */ bool
ChainSolver::ObstacleIntersection(const float& L1, const float& L2, const ChainConfig& chain, const RectangleObstacle& obstacle)
{
	auto chainPoints = Forward(L1, L2, chain);

	const auto& p1 = chainPoints.first;
	const auto& p2 = chainPoints.second;

	const auto& r1 = obstacle.start;
	const auto& r3 = obstacle.end;
	const glm::vec2 r2 = {r3.x, r1.y};
	const glm::vec2 r4 = {r1.x, r3.y};

	auto IntersectsWithRectangle = [&](const glm::vec2& ps, const glm::vec2& pe) -> bool
		{
			// If one of the points is inside of the triangle, the segment intersects
			auto isInside = [&](const glm::vec2& p) 
				{
					return 	p.x >= std::min(r1.x, r3.x) && p.x <= std::max(r1.x, r3.x) &&
							p.y >= std::min(r1.y, r3.y) && p.y <= std::max(r1.y, r3.y);
				};

    		if (isInside(ps) || isInside(pe)) 
			{
				return true;
			} 

			auto ccw = [](const glm::vec2& a, const glm::vec2& b, const glm::vec2& c) 
			{
				return (c.y - a.y) * (b.x - a.x) > (b.y - a.y) * (c.x - a.x);
			};
			
			// If point C and D lie on opposite sides of the line AB, 
			// and points A and B lie on opposite sides of line CD, the segments must intersect.
			auto intersect = [&](const glm::vec2& a, const glm::vec2& b, const glm::vec2& c, const glm::vec2& d) 
			{
				return (ccw(a, c, d) != ccw(b, c, d)) && (ccw(a, b, c) != ccw(a, b, d));
			};

			return intersect(ps, pe, r1, r2) || 
				   intersect(ps, pe, r2, r3) ||
           		   intersect(ps, pe, r3, r4) || 
				   intersect(ps, pe, r4, r1);
		};

	return IntersectsWithRectangle({0, 0}, p1) || IntersectsWithRectangle(p1, p2);
}