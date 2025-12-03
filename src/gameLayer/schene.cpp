#include <schene.h>


Camera moveCameraTowards(Camera from, Camera to, float speed)
{
	Camera newCamera = from;

	float moveSpeed = 1;
	if (glm::distance(from.pos, to.pos) >= speed * moveSpeed * 20)
	{
		newCamera.pos += (to.pos - from.pos) * speed * moveSpeed * 2.f;
	}else
	if (glm::distance(from.pos, to.pos) <= speed * moveSpeed * 0.02)
	{
		newCamera.pos = to.pos;
	}
	else
	{
		newCamera.pos += (to.pos - from.pos) * speed * moveSpeed;
	}

	float rotateSpeed = 0.6;
	if (glm::abs(from.pitch - to.pitch) < speed * rotateSpeed * 0.8)
	{
		newCamera.pitch = to.pitch;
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