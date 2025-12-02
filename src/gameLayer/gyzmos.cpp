#include "gyzmos.h"




void Gyzmos::init()
{

	cubeModel.loadFromFile("cube/cube.obj");



}

void Gyzmos::renderPoint(MainShader &s, Camera &c, glm::vec3 pos, glm::vec3 color)
{
	Transform t;
	t.pos = pos;
	float size = 0.04;
	t.scale = {size,size,size};
	cubeModel.render(s, c, t, color);
}
