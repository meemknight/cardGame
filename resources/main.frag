#version 330 core

layout(location = 0) out vec4 final;

in vec3 normal;
in vec2 uv;
in vec4 fragmentWorldPosition;

uniform sampler2D u_modelTexture;
uniform vec3 u_color;
uniform int u_hasTexture;

void main()
{

	if(u_hasTexture == 0)
	{
		final.rgb = u_color; 
	}else
	{
		vec4 textureC = texture(u_modelTexture, uv).rgba;

		if(textureC.a < 0.1)discard;

		final.rgb = textureC.rgb * u_color; 
	}


	vec3 L = normalize(vec3(0.1, 1, 0));

	float ambient = 0.1;
	float difuse = clamp(dot(L, normalize(normal)), 0, 1 - ambient);

	final.rgb *= ambient + difuse;

	final.a = 1;

}

