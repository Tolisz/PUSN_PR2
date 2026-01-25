#version 460 core

in vec2 TexCoords;
out vec4 FragColor;

uniform usampler2D spaceTexture;
uniform int PathLength;

void main()
{
	vec2 tex_coord = TexCoords.yx;
	// tex_coord.KCS
	uint rawIntVal = texture(spaceTexture, tex_coord).r;

	if (rawIntVal == 65535) // Available configuration
	{
		FragColor = vec4(vec3(0.0f), 1.0f);
	}
	else if (rawIntVal == 65534) // Unavailable configuration
	{
    	FragColor = vec4(1.0f, 0.0f, 0.0f, 1.0f);
	}
	else if (rawIntVal == 65533) // Found Path
	{
		FragColor = vec4(0.0f, 1.0f, 0.0f, 1.0f);
	}
	else // Gradient 
	{
		FragColor = vec4(0.0f, 0.0f, float(rawIntVal) / float(PathLength), 1.0f);
	}
}