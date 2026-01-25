#pragma once 

#include <glad/glad.h>

#include <map>
#include <string>

class IconsSet
{
public:

	void RegisterIcon(std::string iconName, const char* filePath);
	GLuint GetIconTexture(std::string iconName);

private:

	GLuint CreateIconTexture(const char* filePath);

private:

	std::map<std::string, GLuint> m_IconName_Texture;
};
