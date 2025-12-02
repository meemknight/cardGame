#include "camera.h"
#include <math.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

glm::vec3 Camera::getCameraFront()
{
	glm::vec3 front;
	front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
	front.y = sin(glm::radians(pitch));
	front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
	return glm::normalize(front);
}

void Camera::lookAround(float deltaTime, float xPos, float yPos)
{

	const float constraint = 179.0f;

	yaw -= 3 * deltaTime * xPos;
	pitch += 3 * deltaTime * yPos;

	if (yaw > 360)
	{
		yaw -= 360;
	}

	if (yaw < -360)
	{
		yaw += 360;
	}

}

glm::mat4 Camera::getProjectionMatrix()
{
	if (aspectRatio == 0) { return glm::mat4{1.f}; };

	return glm::perspective(fovRadians, aspectRatio, 0.01f,
		100.f);
}

glm::mat4 Camera::getViewMatrix()
{
	return glm::lookAt(pos, glm::vec3(pos) + getCameraFront(), glm::vec3(0.0f, 1.0f, 0.0f));
}

glm::mat4 Camera::getViewProjectionMatrix()
{
	return getProjectionMatrix() * getViewMatrix();
}
