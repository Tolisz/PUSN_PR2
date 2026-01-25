#pragma once 

#include "ChainConfig.hpp"
#include "RectangleObstacle.hpp"

#include <optional>
#include <list>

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

	// Chain Configuration 

	float L1 = 1.0f;	// Length of the first link
	float L2 = 1.0f;	// Length of the second link

	// Chain Logic 

	bool bSetStartChain = true;
	bool bChainSolutionFirst = true;
	std::pair<chain_opt, chain_opt> chainCandidates;

	chain_opt chainConfiguration_start;
	chain_opt chainConfiguration_end;

	// Obstacles Logic 

	obstacle_opt obstacleCandidate;
	std::list<RectangleObstacle> obstacles;
};