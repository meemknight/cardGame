#pragma once

#include<glm/vec2.hpp>
#include<glm/vec3.hpp>
#include<glm/vec4.hpp>
#include <model.h>
#include <camera.h>



void barycentric(glm::vec2 point, glm::vec2 p0, glm::vec2 p1, glm::vec2 p2, float &u, float &v);;

bool pointIntersectTriangle(glm::vec2 point, glm::vec2 a, glm::vec2 b, glm::vec2 c);

bool pointIntersectRect(glm::vec2 point, glm::vec2 p0, glm::vec2 p1, glm::vec2 p2, glm::vec2 p3);


bool intersectAABBCard(glm::vec2 mousePos, AABB aabb, glm::mat4 modelMatrix,
	glm::mat4 viewProjMatrix, float w, float h, gl2d::Renderer2D *renderer = 0);
