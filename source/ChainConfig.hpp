#pragma once 

#include <optional>

struct ChainConfig
{
	// All these angles are in range [0, 360)

	float a1;	// angle (in rad) from OX to first link
	float a2;	// angle (in rad) from first to second link
};

using chain_opt = std::optional<ChainConfig>; 