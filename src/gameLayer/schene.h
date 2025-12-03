#pragma once

#include <camera.h>
#include <platformTools.h>


namespace schene
{

	inline Camera defaultTablePos()
	{
		Camera c = {};

		c.pos = {0,0.426, 0.630};
		c.yaw = -90;
		c.pitch = -37;

		return c;
	}


	inline Camera lookingDownAtBoard()
	{
		Camera c = {};

		//c.pos = {0,0.453, 0.358};
		//c.yaw = -90;
		//c.pitch = -69.7;
		
		c.pos = {0,0.35, 0.35};
		c.yaw = -90;
		c.pitch = -75.7;

		return c;
	}

	inline Camera lookingAtCards()
	{
		Camera c = {};

		//c.pos = {0,0.453, 0.358};
		//c.yaw = -90;
		//c.pitch = -69.7;

		c.pos = {0,0.38, 0.55};
		c.yaw = -90;
		c.pitch = -53.7;

		return c;
	}

	enum
	{
		scheneDefaultTablePos,
		scheneLookingDownAtBoard,
		scheneLookingAtCards,

	};

	inline Camera getSchene(int s)
	{
		switch (s)
		{
		case scheneDefaultTablePos:
			return defaultTablePos();

		case scheneLookingDownAtBoard:
			return lookingDownAtBoard();

		case scheneLookingAtCards:
			return lookingAtCards();

		default:
			permaAssertCommentDevelopement(0, "forgot to add here camera schene");
			return defaultTablePos();
		};
	}


}

Camera moveCameraTowards(Camera from, Camera to, float speed);

struct CameraScheneLogic
{

	Camera c = schene::defaultTablePos();
	int currentSchene = schene::scheneDefaultTablePos;
	bool freeCameraMovement = 0;


	void setSchene(int newSchene)
	{
		currentSchene = newSchene;
	}

	void update(float deltaTime)
	{

		if (!freeCameraMovement)
		{
			
			c = moveCameraTowards(c, schene::getSchene(currentSchene), deltaTime * 8);


		}


	}


};