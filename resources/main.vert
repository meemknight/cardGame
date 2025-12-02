#version 330 core

layout(location = 0) in vec3 in_position;
layout(location = 1) in vec3 in_normal;
layout(location = 2) in vec2 in_uv;

uniform mat4 u_viewProj;
uniform mat4 u_modelMatrix;

//output of vertex shader will be input of fragment shader
out vec3 normal;
out vec2 uv;
out vec4 fragmentWorldPosition;

void main()
{
	//inverse undoes the scaling effect on the normals, but keeps the rotation
	//transpose  adjust the transformation to work correctly on vectors (normals are vectors, not points)
	normal = normalize((transpose(inverse(u_modelMatrix)) * vec4(in_normal, 0.0)).xyz);
	
	uv = in_uv; //assigns the input uv(in_uv) directly to the output variable (uv), hence being passed unchanged to the fragment shader

	fragmentWorldPosition = u_modelMatrix * vec4(in_position, 1); // in_position=vertex position in local space(object space)
	
	//calculates the final position of the vertex from model space(its local coordinates) to clip space. gl_Position tells OpenGL where to draw the vertex on the screen
	gl_Position = u_viewProj * fragmentWorldPosition;


}