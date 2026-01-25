#version 460 core

uniform vec2 rectangle[4]; 

uniform float aspect;
uniform float scaler;

vec2 ConvertWorldToNDC(vec2 worldPos)
{
	if (aspect > 1.0f)
	{
		return vec2(worldPos.x / (aspect * scaler), worldPos.y / scaler);
	}
	else 
	{
		return vec2(worldPos.x / scaler, ( worldPos.y * aspect) / scaler);
	}
}

void main()
{
	vec2 pos = rectangle[gl_VertexID];
	gl_Position = vec4(ConvertWorldToNDC(pos), 0.0f, 1.0f);
}