#include "FrameBuffer.hpp"

#include <cassert>

FrameBuffer::FrameBuffer(const int& width, const int& height)
{
	glGenFramebuffers(1, &m_frameBuffer);
	glGenRenderbuffers(1, &m_renderBuffer);
	glGenTextures(1, &m_colorTexture);

	ChangeDimentions(width, height);

	glBindFramebuffer(GL_FRAMEBUFFER, m_frameBuffer);
	glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, m_renderBuffer);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_colorTexture, 0);

	assert((glCheckFramebufferStatus(GL_FRAMEBUFFER) == GL_FRAMEBUFFER_COMPLETE) && "Framebuffer is not complete");
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

FrameBuffer::~FrameBuffer()
{
	glDeleteFramebuffers(1, &m_frameBuffer);
	glDeleteRenderbuffers(1, &m_renderBuffer);
	glDeleteTextures(1, &m_colorTexture);
}

void FrameBuffer::ChangeDimentions(const int& width, const int& height)
{
	assert(width > 0 && height > 0 && "FrameBuffer have too low width or height");
	// [TODO] Check GL_MAX_RENDERBUFFER_SIZE

	m_width = width;
	m_height = height;

	glBindRenderbuffer(GL_RENDERBUFFER, m_renderBuffer);
	glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, width, height);

	glBindTexture(GL_TEXTURE_2D, m_colorTexture);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	glBindRenderbuffer(GL_RENDERBUFFER, 0);
	glBindTexture(GL_TEXTURE_2D, 0);
}

int FrameBuffer::GetHeight() const
{
	return m_height;
}

int FrameBuffer::GetWidth() const
{
	return m_width;
}

void FrameBuffer::Bind()
{
	glViewport(0, 0, m_width, m_height);
	glBindFramebuffer(GL_FRAMEBUFFER, m_frameBuffer);
}

void FrameBuffer::Unbind()
{
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

GLuint FrameBuffer::GetColorTexture() const
{
	return m_colorTexture;
}
