#pragma once

#include <camera.h>
#include <platformTools.h>


namespace schene
{

	inline Camera defaultTablePos()
	{
		Camera c = {};

		c.pos = {0,0.326, 0.630};
		c.yaw = -90;
		c.pitch = -39;

		return c;
	}


	inline Camera lookingDownAtBoard()
	{
		Camera c = {};

		c.pos = {0,0.453, 0.358};
		c.yaw = -90;
		c.pitch = -69.7;

		return c;
	}

	enum
	{
		scheneDefaultTablePos,
		scheneLookingDownAtBoard,

	};

	inline Camera getSchene(int s)
	{
		switch (s)
		{
		case scheneDefaultTablePos:
			return defaultTablePos();

		case scheneLookingDownAtBoard:
			return lookingDownAtBoard();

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
			
			c = moveCameraTowards(c, schene::getSchene(currentSchene), deltaTime * 6);


		}


	}


};