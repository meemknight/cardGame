#include "gameBoard.h"
#include <cardAssets.h>

void GameBoard::update(float deltaTime)
{

	for (auto &c : playerSide)
	{
		c.update(deltaTime);
	}

	for (auto &c : enemySide)
	{
		c.update(deltaTime);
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
	playerSide[playerCardsCount].target = getPlayerSideTransform(playerCardsCount);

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
	enemySide[enemyCardsCount].target = getEnemySideTransform(enemyCardsCount);

	enemyCardsCount++;
	return true;
}

Transform GameBoard::getPlayerSideTransform(int slotIndex)
{
	Transform t;
	t.pos.y = 0.01;
	t.rotation.x = glm::radians(-90.f);

	t.pos.x = -0.4 + 0.14 * slotIndex;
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

	t.pos.x = -0.4 + 0.14 * slotIndex;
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
