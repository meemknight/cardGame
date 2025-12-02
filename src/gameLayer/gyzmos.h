#pragma once
#include <model.h>


struct Gyzmos
{

	Model cubeModel;

	void init();

	void renderPoint(MainShader &s, Camera &c, glm::vec3 pos, glm::vec3 color = {1,1,1});

};