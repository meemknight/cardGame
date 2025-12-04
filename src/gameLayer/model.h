#pragma once
#include <mesh.h>
#include <vector>
#include <string>
#include <demoShaderLoader.h>
#include <gl2d/gl2d.h>
#include <camera.h>
#include <unordered_map>
#include <mainShader.h>

struct MeshAndData
{

	Mesh mesh = {};
	gl2d::Texture albedo = {};
	
	std::string name = {};
};

struct Transform
{
	glm::vec3 pos = {0,0,0};
	glm::vec3 rotation = {0,0,0};
	glm::vec3 scale = {1,1,1};

	glm::mat4 getModelMatrix();

};

Transform moveTransformTowards(Transform from, Transform to, float speed);

struct AABB
{
	glm::vec3 min = {};
	glm::vec3 max = {};
	glm::vec3 getSize() { return max - min; }
};

struct Model
{

	std::string name;

	std::vector<MeshAndData> meshes;

	void loadFromFile(const char *file);

	void render(MainShader &mainShader,
		Camera &camera, Transform &transform, glm::vec3 color = {1,1,1},
		gl2d::Texture customTexture = {}, int effect = 0);

	AABB aabb = {};

};

