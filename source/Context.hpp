#pragma once 

#include "ChainConfig.hpp"

#include <optional>

enum class AppMode
{
	EDIT_START_END_CHAINS,
	EDIT_OBSTACLES,
	ANIMATION
};

class Context
{
public:

	AppMode mode = AppMode::EDIT_START_END_CHAINS;

	float L1 = 1.0f;	// Length of the first link
	float L2 = 1.0f;	// Length of the second link

	std::optional<ChainConfig> chainConfiguration_start;
	std::optional<ChainConfig> chainConfiguration_end;

	
};