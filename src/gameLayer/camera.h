#pragma once
#include <glm/vec3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/glm.hpp>

struct Camera {

	float yaw = -90.0f;
	float pitch = 0.0f;
	glm::vec3 pos = {0, 0.f, 3.f};
	float aspectRatio = 1;
	float fovRadians = glm::radians(88.f);

	glm::vec3 getCameraFront();

	void lookAround(float deltaTime, float xPos, float yPos);

	glm::mat4 getProjectionMatrix();
	glm::mat4 getViewMatrix();
	glm::mat4 getViewProjectionMatrix();

	void move(glm::vec3 direction, float speed)
	{
		float l = glm::length(direction);
		if (l == 0) { return; }
		direction /= l;
		direction *= speed;

		glm::vec3 newMoveVector = {};
		
		auto cameraFront = getCameraFront();

		newMoveVector += cameraFront * direction.z; //Z movement just means move forward
		newMoveVector.y += direction.y; //we just move on Y up and down always
		
		glm::vec3 vectorToLeft = glm::cross(cameraFront, {0,1,0});
		l = glm::length(vectorToLeft);

		if (l == 0)
		{
			vectorToLeft = {-1,0,0};
		}
		else
		{
			vectorToLeft /= l;
		}

		newMoveVector -= vectorToLeft * direction.x; //the x component means left right movement

		pos += newMoveVector;
	}
};

