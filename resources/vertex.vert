#version 330 core

layout (location = 0) in vec3 p;
layout (location = 1) in vec3 c;


uniform mat4 u_viewProj;
out vec3 v_c;

void main()
{
	
	gl_Position =  u_viewProj * vec4(p, 1);
	v_c = c;
}