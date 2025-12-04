#version 330 core

layout(location = 0) out vec4 final;

in vec3 normal;
in vec2 uv;
in vec4 fragmentWorldPosition;

uniform sampler2D u_modelTexture;
uniform vec3 u_color;
uniform int u_hasTexture;
uniform int u_effect;

uniform vec3 u_camPos;

float luminosity(vec3 color) {
	return dot(color, vec3(0.2126, 0.7152, 0.0722));
}

vec3 screenBlend(vec3 base, vec3 effect) {
	return 1.0 - (1.0 - base) * (1.0 - effect);
}

vec3 stickerBlend(vec3 base, vec3 effect) 
{
	return screenBlend(base, effect);
}


// Gold foil effect
vec3 effectGoldFoil(vec3 baseColor, vec2 uv, vec3 n, vec3 v, vec3 l) {
	float ndotl = clamp(dot(n, l), 0.0, 1.0);
	float spec = pow(clamp(dot(reflect(-l, n), v), 0.0, 1.0), 64.0);
	vec3 foil = vec3(0.9, 0.75, 0.2) * ndotl + vec3(1.0, 0.8, 0.4) * spec * 1.4;
	return stickerBlend(baseColor, foil);
}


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
	
	float iTime = 0.1;

	vec3 v = normalize(u_camPos - fragmentWorldPosition.xyz);    // view direction
	vec3 l = normalize(vec3(0.2, 1, 0.2)); // some constant directional light


	vec3 L = normalize(vec3(0.1, 1, 0));

	float ambient = 0.1;
	float difuse = clamp(dot(L, normalize(normal)), 0, 1 - ambient);

	final.rgb *= ambient + difuse;

	if(u_effect == 1)
	{
		final.rgb = effectGoldFoil(final.rgb * 0.9, uv, normal, v, l);
	}

	final.a = 1;

}

