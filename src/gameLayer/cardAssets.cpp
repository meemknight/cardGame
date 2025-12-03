#include "cardAssets.h"



void CardAssets::loadAll()
{

	cardModel.loadFromFile("basicCard/cardFront.obj");
	cardFrontTexture.loadFromFile(RESOURCES_PATH "basicCard/cardFront.jpg");
	cardBack.loadFromFile(RESOURCES_PATH "basicCard/cardBack.jpg");

	attack.loadFromFile(RESOURCES_PATH "basicCard/attack.png");
	health.loadFromFile(RESOURCES_PATH "basicCard/health.png");
	cost.loadFromFile(RESOURCES_PATH "basicCard/cost.png");

	akaciaFighter.loadFromFile(RESOURCES_PATH "units/akaciaFighter.png");

}



void CardAssets::renderCardAndBackBasics(MainShader &mainShader, 
	Camera &camera, Transform transform)
{

	cardModel.render(mainShader, camera,
		transform, glm::vec3{1,1,1}, cardFrontTexture);

	cardModel.render(mainShader, camera,
		transform, glm::vec3{1,1,1}, attack);

	cardModel.render(mainShader, camera,
		transform, glm::vec3{1,1,1}, health);

	cardModel.render(mainShader, camera,
		transform, glm::vec3{1,1,1}, cost);

	//back
	transform.scale.x *= -1;
	cardModel.render(mainShader, camera,
		transform, glm::vec3{1,1,1}, cardBack);
}