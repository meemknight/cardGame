#pragma once
#include "units.h"
#include <model.h>
#include <camera.h>


struct UnitWithTransform
{

	Transform transform;
	Transform target;
	Unit unit;

	bool isEmpty() { return unit.name == ""; }

	void update(float deltaTime);

};

struct MainShader;
struct UnitTextures;
struct RenderText;
struct CardAssets;


struct GameBoard
{

	constexpr static int MAX_UNITS_CARDS = 8;

	int playerCardsCount = 0;
	int enemyCardsCount = 0;
	UnitWithTransform playerSide[MAX_UNITS_CARDS] = {};
	UnitWithTransform enemySide[MAX_UNITS_CARDS] = {};

	int getPlayerUnitsCount()
	{
		int counter = 0;
		for (auto &c : playerSide)
		{
			if (c.isEmpty()) { break; }
			counter++;
		}
		return counter;
	}

	int getEnemyUnitsCount()
	{
		int counter = 0;
		for (auto &c : enemySide)
		{
			if (c.isEmpty()) { break; }
			counter++;
		}
		return counter;
	}

	void update(float deltaTime, Camera camera, bool looksAtGameBoard, AABB cardAABB,
		glm::vec2 screenMetrics, gl2d::Renderer2D &renderer);

	void render(MainShader &shader,
		Camera &camera, UnitTextures &unitTextures, 
		CardAssets &cardAssets,
		RenderText &renderText, glm::vec2 screenMetrics );

	bool addUnitToPlayer(Unit unit);
	bool addUnitToEnemy(Unit unit);

	bool addUnitWithTransformToPlayer(UnitWithTransform unit);

	bool canAddUnitToPlayer();


	Transform getPlayerSideTransform(int slotIndex);
	Transform getPlayerSideStartTransform(int slotIndex);
	Transform getEnemySideTransform(int slotIndex);
	Transform getEnemySideStartTransform(int slotIndex);
};


struct GameHand
{
	
	std::vector<UnitWithTransform> heldCards;

	int selectedCard = -1;

	void update(float deltatime, Camera camera, bool looksAtCards, AABB cardAABB,
		glm::vec2 screenMetrics, gl2d::Renderer2D &renderer, int hasOneCardSelected);

	void addUnit(Unit unit);

	void render(MainShader &shader,
		Camera &camera, UnitTextures &unitTextures,
		CardAssets &cardAssets,
		RenderText &renderText, glm::vec2 screenMetrics);
	
	Transform getCardHandPositionStart(Camera camera);

	UnitWithTransform extractUnit(int index);

};