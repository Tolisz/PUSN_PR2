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
	auto compute_gamma = [&](const float& a2){ return std::asinf( (L2 * std::sinf(a2)) / norm ); };
	
	config_1.a1 = phi - compute_gamma(config_1.a2); 
	config_2.a1 = phi - compute_gamma(config_2.a2);

	return { { config_1, config_2 } };
}