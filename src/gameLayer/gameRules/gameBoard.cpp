#include "gameBoard.h"
#include <cardAssets.h>
#include <iostream>
#include <schene.h>
#include <intersections.h>
#include <gameLayer.h>

void GameBoard::update(float deltaTime)
{
	
	const float START_SIZE = 0.1;
	const float MAX_SIZE = 0.85;
	const float ADVANCE_SIZE = 0.085;

	{
		auto transform = getPlayerSideTransform(0);

		int counter = getPlayerUnitsCount();

		float maxSize = START_SIZE;

		maxSize += counter * ADVANCE_SIZE;
		maxSize = std::min(maxSize, MAX_SIZE);

		if (counter > 1)
		{
			transform.pos.x -= (maxSize / 2);
		}

		for (auto &c : playerSide)
		{
			c.target = transform;
			c.update(deltaTime);

			if (counter > 1)
			{
				transform.pos.x += (maxSize / (counter - 1));
				transform.pos.y += 0.001;
			}
		}
	}

	{
		
		auto transform = getEnemySideTransform(0);

		int counter = getEnemyUnitsCount();

		float maxSize = START_SIZE;

		maxSize += counter * ADVANCE_SIZE;
		maxSize = std::min(maxSize, MAX_SIZE);

		if (counter > 1)
		{
			transform.pos.x -= (maxSize / 2);
		}

		for (auto &c : enemySide)
		{
			c.target = transform;
			c.update(deltaTime);

			if (counter > 1)
			{
				transform.pos.x += (maxSize / (counter - 1));
				transform.pos.y += 0.001;
			}
		}

	}

}

void GameBoard::render(MainShader &shader, Camera &camera,
	UnitTextures &unitTextures, 
	CardAssets &cardAssets,
	RenderText &renderText, 
	glm::vec2 screenMetrics)
{

	for (auto &c : playerSide)
	{
		cardAssets.renderUnit(shader, camera, c.transform,
			unitTextures, renderText, c.unit, screenMetrics);
	}

	for (auto &c : enemySide)
	{
		cardAssets.renderUnit(shader, camera, c.transform,
			unitTextures, renderText, c.unit, screenMetrics);
	}


}

bool GameBoard::addUnitToPlayer(Unit unit)
{
	if (playerCardsCount >= MAX_UNITS_CARDS)
	{
		return false;
	}

	playerSide[playerCardsCount].unit = unit;
	playerSide[playerCardsCount].transform = getPlayerSideStartTransform(playerCardsCount);
	//playerSide[playerCardsCount].target = getPlayerSideTransform(playerCardsCount);

	playerCardsCount++;
	return true;
}

bool GameBoard::addUnitToEnemy(Unit unit)
{
	if (enemyCardsCount >= MAX_UNITS_CARDS)
	{
		return false;
	}

	enemySide[enemyCardsCount].unit = unit;
	enemySide[enemyCardsCount].transform = getEnemySideStartTransform(enemyCardsCount);
	//enemySide[enemyCardsCount].target = getEnemySideTransform(enemyCardsCount);

	enemyCardsCount++;
	return true;
}

Transform GameBoard::getPlayerSideTransform(int slotIndex)
{
	Transform t;
	t.pos.y = 0.01;
	t.rotation.x = glm::radians(-90.f);

	//t.pos.x = -0.4 + 0.14 * slotIndex;
	t.pos.x = 0;

	t.pos.z = 0.45;

	return t;
}

Transform GameBoard::getPlayerSideStartTransform(int slotIndex)
{
	return Transform();
}

Transform GameBoard::getEnemySideTransform(int slotIndex)
{
	Transform t;
	t.pos.y = 0.01;
	t.rotation.x = glm::radians(-90.f);

	//t.pos.x = -0.4 + 0.14 * slotIndex;
	t.pos.x = 0;

	t.pos.z = 0.2;

	return t;
}

Transform GameBoard::getEnemySideStartTransform(int slotIndex)
{
	return Transform();
}

void UnitWithTransform::update(float deltaTime)
{
	if (isEmpty()) { return; }

	transform = moveTransformTowards(transform, target, deltaTime * 5);

}

void GameHand::update(float deltatime, Camera camera, bool looksAtCards, AABB cardAABB,
	glm::vec2 screenMetrics, gl2d::Renderer2D &renderer)
{

	auto cameraPos = schene::lookingAtCards();

	glm::vec3 startPos = cameraPos.pos;

	glm::vec3 vectorForward = cameraPos.getCameraFront();
	glm::vec3 vectorRight = glm::normalize(glm::cross(vectorForward, glm::vec3(0, 1, 0)));
	glm::vec3 vectorUp = glm::normalize(glm::cross(vectorRight, vectorForward));

	startPos += vectorForward * 0.16f;
	startPos -= vectorUp * 0.16f;

	if (looksAtCards)
		{ startPos += vectorUp * 0.04f; } else { startPos -= vectorUp * 0.04f; }

	Transform cardTransform;
	cardTransform.pos = startPos;
	cardTransform.rotation.x = glm::radians(-76.f);

	float maxSize = 0.0;

	maxSize += heldCards.size() * 0.07;
	maxSize = std::min(maxSize, 0.4f);

	if (heldCards.size() > 1)
	{
		cardTransform.pos -= vectorRight * (maxSize / 2);
	}

	selectedCard = -1;

	int index = 0;
	for (auto &c : heldCards)
	{
		c.target = cardTransform;

		if (intersectAABBCard(platform::getRelMousePosition(), cardAABB,
			cardTransform.getModelMatrix(), camera.getViewProjectionMatrix(),
			screenMetrics.x, screenMetrics.y))
		{
			selectedCard = index;
		}

		if (heldCards.size() > 1)
			{ cardTransform.pos += vectorRight * (maxSize / (heldCards.size() - 1)); }
		cardTransform.pos -= vectorForward * 0.001f;

		c.update(deltatime);
		index++;
	}

	if (selectedCard >= heldCards.size() || !looksAtCards)
	{
		selectedCard = -1;
	}

	if (selectedCard != -1)
	{
		heldCards[selectedCard].target.pos -= vectorForward * 0.02f;
		heldCards[selectedCard].target.pos += vectorUp * 0.08f;

		heldCards[selectedCard].update(deltatime);

	}

	//std::cout << startPos.x << " " << startPos.y << " " << startPos.z << "\n";


}

void GameHand::addUnit(Unit unit)
{
	UnitWithTransform newUnit;

	newUnit.unit = unit;
	newUnit.transform.pos.z = -1;
	newUnit.transform.pos.x = 1;
	newUnit.transform.pos.y = 1;

	heldCards.push_back(newUnit);
}

void GameHand::render(MainShader &shader, Camera &camera,
	UnitTextures &unitTextures, CardAssets &cardAssets,
	RenderText &renderText, glm::vec2 screenMetrics)
{

	for (auto &c : heldCards)
	{
		cardAssets.renderUnit(shader, camera, c.transform,
			unitTextures, renderText, c.unit, screenMetrics);
	}

}
