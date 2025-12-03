#pragma once

#include <gl2d/gl2d.h>
#include <model.h>
#include <unordered_map>

struct RenderText;
struct Unit;

//todo refactor move into card assets v
struct UnitTextures
{

	std::unordered_map<std::string, gl2d::Texture> textures;

	gl2d::Texture get(const std::string &name);


};

struct CardAssets
{

	Model cardModel;
	gl2d::Texture cardFrontTexture;
	gl2d::Texture cardBack;
	gl2d::Texture attack;
	gl2d::Texture health;
	gl2d::Texture cost;

	gl2d::Texture akaciaFighter;

	void renderCardAndBackBasics(MainShader &mainShader, Camera &camera, Transform transform);


	void loadAll();

	void renderUnit(MainShader &mainShader, Camera &camera, Transform transform,
		UnitTextures &unitTextures,
		RenderText &renderText,
		Unit &unit, glm::vec2 windowMetrics
		);




};

