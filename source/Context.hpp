#pragma once 

#include "ChainConfig.hpp"

#include <optional>

enum class AppMode
{
	EDIT_START_END_CHAINS,
	EDIT_OBSTACLES,
	ANIMATION
};

enum class ChainToSet
{
	START,
	END
};

enum class ChainSolution
{
	FIRST,
	SECOND
};

class Context
{
public:

	AppMode mode = AppMode::EDIT_START_END_CHAINS;

	float L1 = 1.0f;	// Length of the first link
	float L2 = 1.0f;	// Length of the second link

	bool bSetStartChain = true;
	bool bChainSolutionFirst = true;
	std::pair<chain_opt, chain_opt> chainCandidates;

	std::optional<chain_opt> chainConfiguration_start;
	std::optional<chain_opt> chainConfiguration_end;
};