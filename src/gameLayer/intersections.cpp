#include "intersections.h"

void barycentric(glm::vec2 p, glm::vec2 p0, glm::vec2 p1, glm::vec2 p2, float &u, float &v)
{
	float x = p.x;
	float y = p.y;

	float a = p0.x - p1.x;
	float b = p0.x - p2.x;
	float c = p0.x - x;
	float d = p0.y - p1.y;
	float e = p0.y - p2.y;
	float f = p0.y - y;

	float div = (a * e - b * d);

	if (div == 0)
	{
		u = 0;
		v = 0;
	}
	else
	{
		u = (c * e - b * f) / div;
		v = (f * a - d * c) / div;
	}

}

bool pointIntersectTriangle(glm::vec2 p, glm::vec2 a, glm::vec2 b, glm::vec2 c)
{
	float u = 0;
	float v = 0;

	barycentric(p, a, b, c, u, v);

	if (bool(u < 0) || bool(v < 0) || bool(u + v > 1))
	{
		return false;
	}

	return true;
}

bool pointIntersectRect(glm::vec2 point, glm::vec2 p0, glm::vec2 p1, glm::vec2 p2, glm::vec2 p3)
{
	if (pointIntersectTriangle(point, p0, p1, p2)) { return true; }
	if (pointIntersectTriangle(point, p1, p2, p3)) { return true; }
	if (pointIntersectTriangle(point, p2, p3, p0)) { return true; }
	if (pointIntersectTriangle(point, p3, p0, p1)) { return true; }

	return false;
}

bool intersectAABBCard(glm::vec2 mousePos, AABB aabb, glm::mat4 modelMatrix, glm::mat4 viewProjMatrix
	, float w, float h, gl2d::Renderer2D *renderer)
{

	glm::vec4 vertexes[4] = {};

	vertexes[0] = glm::vec4(aabb.min.x, aabb.min.y, (aabb.min.z + aabb.max.z) / 2.f, 1);
	vertexes[1] = glm::vec4(aabb.max.x, aabb.min.y, (aabb.min.z + aabb.max.z) / 2.f, 1);
	vertexes[2] = glm::vec4(aabb.max.x, aabb.max.y, (aabb.min.z + aabb.max.z) / 2.f, 1);
	vertexes[3] = glm::vec4(aabb.min.x, aabb.max.y, (aabb.min.z + aabb.max.z) / 2.f, 1);

	for (int i = 0; i < 4; i++)
	{
		vertexes[i] = modelMatrix * vertexes[i];

		//gyzmos.renderPoint(shader, camera.c, vertexes[i]);

		vertexes[i] = viewProjMatrix * vertexes[i];

		vertexes[i].x /= vertexes[i].w;
		vertexes[i].y /= vertexes[i].w;
		vertexes[i].z /= vertexes[i].w;

		vertexes[i].x += 1;
		vertexes[i].y += 1;
		vertexes[i].x /= 2;
		vertexes[i].y /= 2;
		vertexes[i].x *= w;
		vertexes[i].y *= h;
		vertexes[i].y = h - vertexes[i].y;

		if (renderer)
		{
			renderer->renderRectangle({glm::vec2(vertexes[i]), 10, 10}, Colors_Red);
		}

	}

	if (pointIntersectRect(mousePos, vertexes[0], vertexes[1], vertexes[2],
		vertexes[3]))
	{
		return true;
	}

	return false;
}
