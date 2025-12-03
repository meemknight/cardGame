#pragma once

#include <glad/glad.h>
#include <demoShaderLoader.h>
#include <glm/vec3.hpp>
#include <camera.h>
#include <gl2d/gl2d.h>

struct SkyBox
{
	GLuint texture = 0;				//environment cubemap
	GLuint convolutedTexture = 0;	//convoluted environment (used for difuse iradiance)
	GLuint preFilteredMap = 0;		//multiple mipmaps used for speclar 
	glm::vec3 color = {1,1,1};
	void clearTextures();
};

struct SkyBoxLoaderAndDrawer
{
	GLuint vertexArray = 0;
	GLuint vertexBuffer = 0;
	GLuint captureFBO;


	void createGpuData();


	struct
	{
		Shader shader;
		GLuint modelViewUniformLocation;
		GLuint u_rotation1;
	}normalSkyBox;

	struct
	{
		Shader shader;
		GLuint u_lightPos;
		GLuint u_color1;
		GLuint u_color2;
		GLuint u_groundColor;
		GLuint u_g;
		GLuint u_useGround;
		GLuint u_viewProjection;
		GLuint u_noSun;
	}atmosphericScatteringShader;

	struct
	{
		Shader shader;
		GLuint u_equirectangularMap;
		GLuint modelViewUniformLocation;

	}hdrtoCubeMap;

	struct
	{
		Shader shader;
		GLuint u_environmentMap;
		GLuint u_sampleQuality;
		GLuint modelViewUniformLocation;

	}convolute;

	struct
	{
		Shader shader;
		GLuint u_environmentMap;
		GLuint u_roughness;
		GLuint u_sampleCount;
		GLuint modelViewUniformLocation;

	}preFilterSpecular;


	enum CrossskyBoxFormats
	{
		BottomOfTheCrossRight,
		BottomOfTheCrossDown,
		BottomOfTheCrossLeft,
	};

	void loadTexture(const char *name, SkyBox &skyBox, int format = 0);
	void loadHDRtexture(const char *name, SkyBox &skyBox, GLuint frameBuffer);
	

	//, GLuint frameBuffer is the default fbo
	void createConvolutedAndPrefilteredTextureData(SkyBox &skyBox,
		float sampleQuality = 0.025, unsigned int specularSamples = 1024);

	void drawSkyBox(glm::mat4 viewProjMat,
		SkyBox skyBox);


	void clearOnlyGPUdata();

	void atmosphericScattering(glm::vec3 sunPos, glm::vec3 color1, glm::vec3 color2,
		glm::vec3 groundColor, bool useGroundColor, float g,
		SkyBox &skyBox, bool noSun);

};


/*

"right.jpg",
"left.jpg",
"top.jpg",
"bottom.jpg",
"front.jpg",
"back.jpg"

*/

