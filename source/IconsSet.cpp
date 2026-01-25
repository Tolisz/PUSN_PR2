#include "IconsSet.hpp"

#include <stb_image.h>
#include <iostream>
#include <cassert>

void IconsSet::RegisterIcon(std::string iconName, const char* filePath)
{
    GLuint newTexture = CreateIconTexture(filePath);
    m_IconName_Texture.insert({ iconName, newTexture });
}

GLuint IconsSet::GetIconTexture(std::string iconName)
{
    assert(m_IconName_Texture.contains(iconName) && "Icon name is not found. The name is not registered");
	return m_IconName_Texture.at(iconName);
}

GLuint IconsSet::CreateIconTexture(const char* filePath)
{
    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int width, height, nrChannels;
    unsigned char* data = stbi_load(filePath, &width, &height, &nrChannels, 0);
    if (data)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        std::cout << "Failed to load texture from file [" << filePath << "]" << std::endl;
    }
    stbi_image_free(data);

    return texture;
}
