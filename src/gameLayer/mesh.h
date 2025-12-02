#pragma once

#include <glad/glad.h>
#include <glm/vec3.hpp>


struct Mesh
{

	GLuint vaoID = 0;
	GLuint vboID = 0;
	GLuint iboID = 0;
	int vertexCount = 0;

	void loadFromData(float *data, int size, unsigned short *indices, int indicesSize);
};
