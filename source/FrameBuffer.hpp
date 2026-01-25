#pragma once 

#include <glad/glad.h>


class FrameBuffer
{
public:

	FrameBuffer(const int& width, const int& height);
	~FrameBuffer();

	void ChangeDimentions(const int& width, const int& height);
	int GetWidth() const;
	int GetHeight() const;

	void Bind();
	void Unbind();

	GLuint GetColorTexture() const;

private:

	GLuint m_frameBuffer;
	GLuint m_renderBuffer;
	GLuint m_colorTexture;

	int m_width;
	int m_height;
};