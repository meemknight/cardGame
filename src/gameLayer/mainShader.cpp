#include <mainShader.h>
#include <glm/glm.hpp>

void MainShader::load()
{

	shader.loadShaderProgramFromFile(
		RESOURCES_PATH "main.vert",
		RESOURCES_PATH "main.frag"
	); //reads the vertex and fragment shader and links them into a program

	//retrieving the locations so I know where to send each piece of data
	u_viewProjectionMatrixLocation = shader.getUniform("u_viewProj"); //will update this matrix in vertex shader each frame, so the GPU knwos where to place and orient objecs relative to the camera
	u_modelTexture = shader.getUniform("u_modelTexture"); //will apply the texture to the object each frame
	u_modelMatrixLocation = shader.getUniform("u_modelMatrix");
	u_colorLocation = shader.getUniform("u_color");
	u_hasTexture = shader.getUniform("u_hasTexture");
	u_effect = shader.getUniform("u_effect");
	u_camPos = shader.getUniform("u_camPos");

	
}

