#include "mesh.h"



// position: x y z
// normals: x y z
// uvs: x y

//loads the model data
void Mesh::loadFromData(float *data, 
	int size, unsigned short *indices, int indicesSize)
{

	*this = {};

	if (!data || !size || !indices || !indicesSize) { return; }

	glGenBuffers(1, &vboID);
	glGenBuffers(1, &iboID);
	glGenVertexArrays(1, &vaoID);

	glBindVertexArray(vaoID);
	
	glBindBuffer(GL_ARRAY_BUFFER, vboID);
	glBufferData(GL_ARRAY_BUFFER, size, data, GL_STATIC_DRAW); //GL_STATIC_DRAW-indicates that the data will not change frequently

	glEnableVertexAttribArray(0); 
	glVertexAttribPointer(0, 3, GL_FLOAT, 0, 8 * sizeof(float), 0); //0=attribute location in vertex shader, 3=3 floats, GL_FLOAT=data type of each component, 8*sizeof(float)=distance in bytes vetween consecutive vertices (3 floats for position, 3 floats for normals,2 for texture coordinates)
	glEnableVertexAttribArray(1); //enables the second vertex attribute (the one at location 1)
	glVertexAttribPointer(1, 3, GL_FLOAT, 0, 8 * sizeof(float), (void*)(3 * sizeof(float))); //1=attribute location in vertex shader, 3=3 floats, GL_FLOAT=data type of each component, 8*sizeof(float)=distance in bytes vetween consecutive vertices (3 floats for position, 3 floats for normals, 2 for texture coordinates), (void*)(3*sizeof(float)))=skips over the position data
	glEnableVertexAttribArray(2); //enables the third vertex attribute (the one at location 2)
	glVertexAttribPointer(2, 2, GL_FLOAT, 0, 8 * sizeof(float), (void *)(6 * sizeof(float)));

	
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, iboID);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, indicesSize, indices, GL_STATIC_DRAW);


	//unbinding the VAO
	glBindVertexArray(0);

	//vertexCount will be used to know how man vertices to draw
	vertexCount = indicesSize / sizeof(unsigned short); //sizeof(unsgined short)=sizeof each index
		



}
