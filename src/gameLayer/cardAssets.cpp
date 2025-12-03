#include "cardAssets.h"
#include <renderTextToTexture.h>
#include <gameRules/units.h>


void CardAssets::loadAll()
{

	cardModel.loadFromFile("basicCard/cardFront.obj");
	cardFrontTexture.loadFromFile(RESOURCES_PATH "basicCard/cardFront.jpg");
	cardBack.loadFromFile(RESOURCES_PATH "basicCard/cardBack.jpg");

	attack.loadFromFile(RESOURCES_PATH "basicCard/attack.png");
	health.loadFromFile(RESOURCES_PATH "basicCard/health.png");
	cost.loadFromFile(RESOURCES_PATH "basicCard/cost.png");

	fireTexture.loadFromFile(RESOURCES_PATH "basicCard/fire.png");;
	waterTexture.loadFromFile(RESOURCES_PATH "basicCard/water.png");;
	earthTexture.loadFromFile(RESOURCES_PATH "basicCard/leaf.png");;
	iceTexture.loadFromFile(RESOURCES_PATH "basicCard/ice.png");;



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

void CardAssets::renderElement(MainShader &mainShader, Camera &camera, Transform transform, int element)
{
	
	if (element == elementFire)
	{
		cardModel.render(mainShader, camera, transform,
			{1,1,1}, fireTexture);
	}
	else if (element == elementWater)
	{
		cardModel.render(mainShader, camera, transform,
			{1,1,1}, waterTexture);
	}
	else if (element == elementEarth)
	{
		cardModel.render(mainShader, camera, transform,
			{1,1,1}, earthTexture);
	}
	else if (element == elementIce)
	{
		cardModel.render(mainShader, camera, transform,
			{1,1,1}, iceTexture);
	}

}

gl2d::Texture UnitTextures::get(const std::string &name)
{
	auto found = textures.find(name);

	if (found != textures.end())
	{
		return found->second;
	}

	gl2d::Texture t;
	
	std::string path = RESOURCES_PATH "units/" + name + ".png";

	t.loadFromFile(path.c_str());

	textures[name] = t;

	return t;
}



void CardAssets::renderUnit(MainShader &mainShader, 
	Camera &camera, 
	Transform transform, 
	UnitTextures &unitTextures, 
	RenderText &renderText, Unit &unit, glm::vec2 windowMetrics)
{

	if (unit.name == "" && unit.texture == "") { return; }

	renderCardAndBackBasics(mainShader, camera, transform);

	cardModel.render(mainShader, camera, transform,
		{1,1,1}, unitTextures.get(unit.texture));
	
	renderElement(mainShader, camera, transform, unit.element);

	renderText.start();
	renderText.renderTitle(unit.name.c_str());
	renderText.renderLife(unit.life, unit.maxLife);
	renderText.renderAttack(unit.attack);
	renderText.renderCost(unit.cost);
	renderText.end({windowMetrics.x, windowMetrics.y});

	cardModel.render(mainShader, camera, transform, {1,1,1}, renderText.frameBuffer.texture);



}
