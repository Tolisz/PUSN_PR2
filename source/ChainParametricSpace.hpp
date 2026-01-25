#pragma once

#include "ChainSolver.hpp"
#include "Shader.hpp"
#include "FrameBuffer.hpp"

#include <array>
#include <list>
#include <cstdint>

class ChainParametricSpace
{
public:

	ChainParametricSpace();
	~ChainParametricSpace();

	std::uint16_t& operator()(const int a1, const int a2);
	const std::uint16_t& operator()(const int a1, const int a2) const;

	int GetSpaceSize() const;
	GLuint GetTexture() const;

	void UpdateSpace(const float& L1, const float& L2, const std::list<RectangleObstacle>& obstacles);
	void FindPath(const ChainConfig& start, const ChainConfig& end);
	bool PathFound();
	
	ChainConfig InterpolateFoundPath(const float& t);

private:

	void CreateSpaceTexture();
	void UpdateSpaceTexture();

	void RenderToFrameBuffer();

private:

	static constexpr int SPACE_SIZE = 360;

	const std::uint16_t mark_availableConfiguration = 65535;
	const std::uint16_t mark_obstacle = mark_availableConfiguration - 1;
	const std::uint16_t mark_path = mark_obstacle - 1; 
	
	// 1... - gradient
	std::array<std::uint16_t, SPACE_SIZE * SPACE_SIZE> m_Space;

	std::optional<std::list<ChainConfig>> m_ChainPath = std::nullopt;

	// OpenGL things
	FrameBuffer m_FrameBuffer;
	Shader m_SpaceShader;
	GLuint m_dummyVAO;
	GLuint m_SpaceTexture;
};
