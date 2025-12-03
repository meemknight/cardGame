#version 430

layout(location = 0) out vec4 a_outColor;
layout (location = 1) out vec4 out_screenSpacePositions;
layout (location = 2) out ivec3 out_normals;
layout (location = 3) out vec3 out_bloom;
layout (location = 4) out float out_materials;



in vec3 v_viewDirection;

layout(binding = 0) uniform samplerCube u_skybox1;


uniform float u_rotation1;


float remapFunction(float x)
{
	float a = 0.98;

	return (0.5/(1-a))*x  + (-0.5*a/(1-a));
}


vec3 toLinearSRGB(vec3 sRGB)
{
	bvec3 cutoff = lessThan(sRGB, vec3(0.04045));
	vec3 higher = pow((sRGB + vec3(0.055))/vec3(1.055), vec3(2.4));
	vec3 lower = sRGB/vec3(12.92);
	return mix(higher, lower, cutoff);
}

float toLinearSRGB(float sRGB)
{
	bool cutoff = sRGB < float(0.04045);
	float higher = pow((sRGB + float(0.055))/float(1.055), float(2.4));
	float lower = sRGB/float(12.92);
	return mix(higher, lower, cutoff);
}


float toLinear(float a)
{

	return toLinearSRGB(a);
}

vec3 toLinear(vec3 a)
{
	return toLinearSRGB(a);
}

//https://www.neilmendoza.com/glsl-rotation-about-an-arbitrary-axis/
mat4 rotationMatrix(vec3 axis, float angle)
{
	axis = normalize(axis);
	float s = sin(angle);
	float c = cos(angle);
	float oc = 1.0 - c;
	
	return mat4(oc * axis.x * axis.x + c,           oc * axis.x * axis.y - axis.z * s,  oc * axis.z * axis.x + axis.y * s,  0.0,
				oc * axis.x * axis.y + axis.z * s,  oc * axis.y * axis.y + c,           oc * axis.y * axis.z - axis.x * s,  0.0,
				oc * axis.z * axis.x - axis.y * s,  oc * axis.y * axis.z + axis.x * s,  oc * axis.z * axis.z + c,           0.0,
				0.0,                                0.0,                                0.0,                                1.0);
}

float radians(float d)
{
	return d * 2.f * 3.1415926 / 360.f;
}

void main() 
{

	// Sample the skybox using the view direction
	vec3 skyColor1 = texture(u_skybox1, normalize( ( rotationMatrix(vec3(1,0,0),radians(-15.f)) * vec4(v_viewDirection,1) ).rgb )   ).rgb;


	// Calculate the direction from the fragment to the sun



	skyColor1.rgb *= 1.2f; //brighten the sky
	//sunColor.rgb *= 1.0f; //brighten the sky


	a_outColor.rgb = pow(skyColor1.rgb, vec3(1.f/2.2));

	

	// Ensure that the alpha channel is 1.0
	a_outColor.a = 1.0;

	out_bloom.rgb = vec3(0,0,0);
	out_materials = 0;
}