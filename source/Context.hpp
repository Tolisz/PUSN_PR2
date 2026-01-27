#pragma once 

#include "ChainConfig.hpp"
#include "RectangleObstacle.hpp"
#include "ChainParametricSpace.hpp"

#include <optional>
#include <list>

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
	
	std::optional<std::list<RectangleObstacle>::iterator> obstacleToChange;
	std::optional<int> obstacleCorner; // 0 - start; 1 - {end.x, start.y}; 2 - end; 3 - {start.x, end.y}

	// Parametric Space 
	ChainParametricSpace parametricSpace;

	// Animation Logic and Parameters
	bool bPlayAnimation = false;
	float animationDuration = 2.0f;	// Duration in seconds
	float animationPercent = 0.0f;	// value in [0, 1]
};