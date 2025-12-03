#include <schene.h>


Camera moveCameraTowards(Camera from, Camera to, float speed)
{
	Camera newCamera = from;

	float moveSpeed = 1;

	if (glm::distance(from.pos, to.pos) <= speed * moveSpeed * 0.02)
	{
		if (glm::distance(from.pos, to.pos) <= speed * moveSpeed * 0.002)
		{
			newCamera.pos = to.pos;
		}
		else
		{
			newCamera.pos += glm::normalize(to.pos - from.pos) * speed * moveSpeed * 0.002f;
		}
	}
	else
	{
		newCamera.pos += (to.pos - from.pos) * speed * moveSpeed;
	}

	float rotateSpeed = 0.8;
	if (glm::abs(from.pitch - to.pitch) < speed * rotateSpeed * 0.2)
	{
		if (glm::abs(from.pitch - to.pitch) < speed * rotateSpeed * 0.08)
		{
			newCamera.pitch = to.pitch;
		}
		else
		{
			newCamera.pitch += ((to.pitch - from.pitch) > 0 ? 1 : -1) * speed * rotateSpeed * 0.08f;
		}
	
	}
	else
	{
		newCamera.pitch += (to.pitch - from.pitch) * speed * rotateSpeed;
	}
	
	if (glm::abs(from.yaw - to.yaw) < speed * rotateSpeed * 0.8)
	{
		newCamera.yaw = to.yaw;
	}
	else
	{
		newCamera.yaw += (to.yaw - from.yaw) * speed * rotateSpeed;
	}
	

	return newCamera;
}