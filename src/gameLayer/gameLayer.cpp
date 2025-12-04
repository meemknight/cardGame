#define GLM_ENABLE_EXPERIMENTAL
#include "gameLayer.h"
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtx/transform.hpp>
#include "platformInput.h"
#include "imgui.h"
#include <iostream>
#include <sstream>
#include "imfilebrowser.h"
#include <gl2d/gl2d.h>
#include <platformTools.h>
#include <IconsForkAwesome.h>
#include <imguiTools.h>
#include <logs.h>
#include <demoShaderLoader.h>
#include <camera.h>
#include <mainShader.h>
#include <model.h>
#include <gyzmos.h>
#include <schene.h>
#include <cardAssets.h>
#include <renderTextToTexture.h>
#include <gameRules/units.h>
#include <intersections.h>
#include <gameRules/gameBoard.h>
#include <skyBoxRenderer.h>
#include <glui/glui.h>


#define USE_GPU_ENGINE 0
extern "C"
{
	__declspec(dllexport) unsigned long NvOptimusEnablement = USE_GPU_ENGINE;
	__declspec(dllexport) int AmdPowerXpressRequestHighPerformance = USE_GPU_ENGINE;
}


CameraScheneLogic camera;


MainShader shader;
Gyzmos gyzmos;
Model table;
float cameraSpeed = 1;

CardAssets cardAssets;
RenderText renderText;
UnitTextures unitTextures;
gl2d::Renderer2D renderer2D;
GameBoard gameBoard;
SkyBoxLoaderAndDrawer skyBoxDrawer;
SkyBox mainSkyBox;
GameHand gameHand;

int cardInHandSelected = -1;

bool initGame()
{

	platform::log("Init");

	shader.load();

	table.loadFromFile("table/table.obj");


	gyzmos.init();

	camera.setSchene(schene::scheneDefaultTablePos);

	cardAssets.loadAll();

	renderText.init();

	renderer2D.create();

	skyBoxDrawer.createGpuData();
	skyBoxDrawer.loadHDRtexture(RESOURCES_PATH "Newport_Loft_Ref.hdr", mainSkyBox, 0);

	//gameBoard.addUnitToPlayer(getUnit(Unit::snowMan));
	//gameBoard.addUnitToPlayer(getUnit(Unit::snowMan));
	//gameBoard.addUnitToPlayer(getUnit(Unit::smallPine));

	//gameBoard.addUnitToEnemy(getUnit(Unit::snowMan));
	//gameBoard.addUnitToEnemy(getUnit(Unit::smallPine));

	gameHand.addUnit(getUnit(Unit::fireSlime));

	return true;
}

int currentGameSchene = schene::scheneLookingAtCards;

bool gameLogic(float deltaTime, platform::Input &input)
{
#pragma region init stuff
	int w = 0; int h = 0;
	w = platform::getFrameBufferSizeX(); //window w
	h = platform::getFrameBufferSizeY(); //window h

	glViewport(0, 0, w, h);
	glClearColor(0.2, 0.2, 0.25, 1);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glEnable(GL_CULL_FACE);
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);

	camera.c.aspectRatio = (float)w / h;

	renderer2D.updateWindowMetrics(w, h);

#pragma endregion
	
	{
		auto view = camera.c.getViewMatrix();
		auto proj = camera.c.getProjectionMatrix();

		view[3][0] = 0;
		view[3][1] = 0.1;
		view[3][2] = 0;

		skyBoxDrawer.drawSkyBox(proj * view, mainSkyBox);
	}


	if (camera.freeCameraMovement)
	{

		const float moveSpeed = cameraSpeed * deltaTime;
		glm::vec3 movement = {};

		if (input.buttons[platform::Button::A].held)
		{
			movement.x += 1;
		}

		if (input.buttons[platform::Button::D].held)
		{
			movement.x -= 1;
		}

		if (input.buttons[platform::Button::W].held)
		{
			movement.z += 1;
		}

		if (input.buttons[platform::Button::S].held)
		{
			movement.z -= 1;
		}

		if (input.buttons[platform::Button::Q].held)
		{
			movement.y -= 1;
		}

		if (input.buttons[platform::Button::E].held)
		{
			movement.y += 1;
		}

		camera.c.move(movement, moveSpeed);

		{
			static glm::vec2 m = {};
			glm::vec2 m2 = m - glm::vec2{input.mouseX, input.mouseY};
			float lookAroundSpeed = 0.02;
			if (!platform::isRMouseHeld()) { lookAroundSpeed = 0; }
			camera.c.lookAround(lookAroundSpeed, m2.x, m2.y);
			m = {input.mouseX, input.mouseY};
		}
	}
	else
	{
		camera.update(deltaTime);

		//if (input.buttons[platform::Button::NR1].held)
		//{
		//	camera.setSchene(schene::scheneDefaultTablePos);
		//}
		//
		//if (input.buttons[platform::Button::NR2].held)
		//{
		//	camera.setSchene(schene::scheneLookingDownAtBoard);
		//}
		//
		//if (input.buttons[platform::Button::NR3].held)
		//{
		//	camera.setSchene(schene::scheneLookingAtCards);
		//}
	};

	if (input.buttons[platform::Button::NR4].pressed)
	{
		gameHand.addUnit(getUnit(Unit::fireSlime));
	}

	if (input.buttons[platform::Button::NR5].pressed)
	{
		gameBoard.addUnitToPlayer(getUnit(Unit::fireSlime));
	}

	if (input.buttons[platform::Button::NR6].pressed)
	{
		gameBoard.addUnitToEnemy(getUnit(Unit::snowMan));
	}

	camera.setSchene(currentGameSchene);

#pragma region environment
	{

		float worldScale = 2;

		Transform tableTransform;
		tableTransform.pos -= table.aabb.min * worldScale;
		tableTransform.pos -= table.aabb.getSize() / 2.f * worldScale;
		tableTransform.pos.y -= table.aabb.getSize().y/2.f * worldScale + 0.0001;
		tableTransform.scale *= worldScale;
		tableTransform.pos.z += 0.18;
		table.render(shader, camera.c, tableTransform);

	}
#pragma endregion

	//gyzmos.renderPoint(shader, camera.c, {0,0,0}, {1,0,0});

	//for (int x = -5; x < 5; x++)
	//	for (int y = -5; y < 5; y++)
	//		for (int z = -5; z < 5; z++)
	//		{
	//
	//			gyzmos.renderPoint(shader, camera, {x,y,z});
	//
	//		}
	


	bool intersectCard = 0;

	//{
	//	Transform cardT;
	//	cardT.pos.y = 0.01;
	//	cardT.rotation.x = glm::radians(-90.f);
	//
	//
	//	Unit unit = getUnit(Unit::snowMan);
	//
	//	cardAssets.renderUnit(shader, camera.c, cardT,
	//		unitTextures, renderText, unit, {w, h});
	//
	//	if (intersectAABBCard(
	//		platform::getRelMousePosition(),
	//		cardAssets.cardModel.aabb, cardT.getModelMatrix(),
	//		camera.c.getViewProjectionMatrix(), w, h
	//		))
	//	{
	//		intersectCard = true;
	//	}
	//
	//}

#pragma region gameplay stuff

	if (cardInHandSelected >= gameHand.heldCards.size())
	{
		cardInHandSelected = -1;
	}


	gameBoard.update(deltaTime, camera.c, camera.currentSchene == schene::scheneLookingDownAtBoard,
		cardAssets.cardModel.aabb, {w, h}, renderer2D);

	gameBoard.render(shader, camera.c, unitTextures, cardAssets, renderText,
		{w, h});

	gameHand.update(deltaTime, camera.c, camera.currentSchene == schene::scheneLookingAtCards, 
		cardAssets.cardModel.aabb, {w, h}, renderer2D, cardInHandSelected);

	gameHand.render(shader, camera.c, unitTextures, cardAssets, renderText, {w, h});

	
	if (camera.currentSchene == schene::scheneLookingAtCards)
	{

		if (cardInHandSelected == -1 && platform::isLMousePressed())
		{
			cardInHandSelected = gameHand.selectedCard;
		}


	}

	if (cardInHandSelected != -1)
	{

		gameHand.heldCards[cardInHandSelected].target = gameHand.getCardHandPositionStart(camera.c);

		if (camera.currentSchene == schene::scheneLookingAtCards)
		{
			if (!platform::isLMouseHeld())
			{
				cardInHandSelected = -1;
			}
		}
		else if (camera.currentSchene == schene::scheneLookingDownAtBoard)
		{
			if (!platform::isLMouseHeld())
			{
				//place card down

				if (gameBoard.canAddUnitToPlayer())
				{
					auto extractedUnit = gameHand.extractUnit(cardInHandSelected);

					if (!extractedUnit.isEmpty())
					{
						gameBoard.addUnitWithTransformToPlayer(extractedUnit);
					}
				}
				else
				{
					//cant add more units message
				}

				cardInHandSelected = -1;
			}
		}

	}


	

#pragma endregion



#pragma region ui

	glm::vec2 mousePosition = platform::getRelMousePosition();
	//renderer2D.renderRectangle({mousePosition, 5, 5}, {1,0,1,1});

	{
		glui::Frame screen({0, 0, w, h});


		if (currentGameSchene == schene::scheneLookingAtCards)
		{

			auto lookAtBoardBox = glui::Box().xDimensionPercentage(1.f).yTop().yDimensionPercentage(0.5)();
			//renderer2D.renderRectangle(lookAtBoardBox, {1,0,0,0.2});

			if (glui::aabb(lookAtBoardBox, mousePosition))
			{
				currentGameSchene = schene::scheneLookingDownAtBoard;
			}

		}
		else if (currentGameSchene == schene::scheneLookingDownAtBoard)
		{

			auto lookAtCards = glui::Box().xDimensionPercentage(1.f).yBottom().yDimensionPercentage(0.16)();
			//renderer2D.renderRectangle(lookAtCards, {1,0,0,0.2});

			if (glui::aabb(lookAtCards, mousePosition))
			{
				currentGameSchene = schene::scheneLookingAtCards;
			}

		}

	}

#pragma endregion







	renderer2D.flush();

	ImGui::PushMakeWindowNotTransparent();
	ImGui::Begin("Test Imgui");

	if (intersectCard)
	{
		ImGui::greenButton("selected", {});
	}
	else
	{
		ImGui::redButton("not selected", {});
	}

	ImGui::Text("Camera editor");

	ImGui::Checkbox("Free camera movement", &camera.freeCameraMovement);

	if (camera.freeCameraMovement)
	{
		ImGui::DragFloat("cameraSpeed", &cameraSpeed, 0.2);
		ImGui::DragFloat3("CameraPosition", &camera.c.pos[0]);
		ImGui::DragFloat("CameraYaw", &camera.c.yaw);
		ImGui::DragFloat("CameraPitch", &camera.c.pitch);
	}
	ImGui::SliderAngle("CameraFOV", &camera.c.fovRadians);
	
	ImGui::PopMakeWindowNotTransparent();
	ImGui::End();

	return true;
#pragma endregion

}

//This function might not be be called if the program is forced closed
void closeGame()
{


}
