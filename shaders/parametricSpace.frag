#version 460 core

in vec2 TexCoords;
out vec4 FragColor;

uniform usampler2D spaceTexture;

void main()
{
	uint rawIntVal = texture(spaceTexture, TexCoords).r;

	if (rawIntVal == 65535) // Available configuration
	{
		FragColor = vec4(vec3(0.0f), 1.0f);
	}
	else if (rawIntVal == 65534) // Unavailable configuration
	{
    	FragColor = vec4(1.0f, 0.0f, 0.0f, 1.0f);
	}
	else 
	{
		FragColor = vec4(0.0f, 1.0f, 0.0f, 1.0f);
	}
}