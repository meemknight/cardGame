#pragma once

#include <demoShaderLoader.h>
#include <glm/vec3.hpp>


struct MainShader
{

	Shader shader;

	GLint u_viewProjectionMatrixLocation = -1;
	GLint u_modelMatrixLocation = -1;
	GLint u_modelTexture = -1;
	GLint u_colorLocation = -1;
	GLint u_hasTexture = -1;
	GLint u_effect = -1;
	GLint u_camPos = -1;
	

	void load();

};