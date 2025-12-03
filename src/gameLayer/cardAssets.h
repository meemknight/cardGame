#pragma once

#include <gl2d/gl2d.h>
#include <model.h>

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
};