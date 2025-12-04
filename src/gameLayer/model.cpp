#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/transform.hpp>

#include "model.h"

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <iostream>
#include <filesystem>
#include <fstream>


std::string getRootPath(const char *file)
{
	std::filesystem::path filePath(file);
	return filePath.parent_path().string();
}

void Model::loadFromFile(const char *file)
{
	*this = {}; //clear the model

	name = file;

	std::string fullPath = RESOURCES_PATH;
	fullPath += file;

	auto rootFile = getRootPath(fullPath.c_str());
	

	Assimp::Importer importer; //initializing the Assimp Importer

	//keep only triangles from the mesh (ignore line and point primitives)
	importer.SetPropertyInteger(AI_CONFIG_PP_SBP_REMOVE, aiPrimitiveType_LINE | aiPrimitiveType_POINT);
	//ensures normals are preserved during the loading process (for lighting calculations)
	importer.SetPropertyInteger(AI_CONFIG_PP_RVC_FLAGS, aiComponent_NORMALS);


	//read the file
	{

		//reads the specified file and: converts all faces to triangles, generates UV coordinates for texturing and generates normals if they are not present in the model
		const aiScene *scene = importer.ReadFile(fullPath.c_str(),
			aiProcess_Triangulate | aiProcess_GenUVCoords | aiProcess_GenNormals); 

		//scene=object from Assimp that represents the entire model file. A scene consists of many nodes (including the rootNode=parent of all other nodes in the scene).
		//node is a part of the model and contains meshes
		//meshes contain the geometry for rendering the object
		if (scene)
		{

			aabb.min = {999999,999999,999999};
			aabb.max = {-999999,-999999,-999999};

			//many nodes in the scene
			for (unsigned int i = 0; i < scene->mRootNode->mNumChildren; ++i)
			{

				const aiNode *node = scene->mRootNode->mChildren[i];

				//each node has meshes
				for (int m = 0; m < node->mNumMeshes; m++)
				{
					const aiMesh *mesh = scene->mMeshes[node->mMeshes[m]];

					MeshAndData meshAndData;

					//load

					std::vector<float> vertices;
					vertices.reserve(mesh->mNumVertices * 3); //for mNumVertices, we will need  mNumVertices * 3 floats in the vertices vector to store the position of each vertex

					for (unsigned int v = 0; v < mesh->mNumVertices; ++v) //looping through all vertices for storing their positions, normals and UV textures
					{
						vertices.push_back(mesh->mVertices[v].x);
						vertices.push_back(mesh->mVertices[v].y);
						vertices.push_back(mesh->mVertices[v].z);

						vertices.push_back(mesh->mNormals[v].x);
						vertices.push_back(mesh->mNormals[v].y);
						vertices.push_back(mesh->mNormals[v].z);

						vertices.push_back(mesh->mTextureCoords[0][v].x);
						vertices.push_back(mesh->mTextureCoords[0][v].y);

						if (mesh->mVertices[v].x < aabb.min.x) { aabb.min.x = mesh->mVertices[v].x; }
						if (mesh->mVertices[v].y < aabb.min.y) { aabb.min.y = mesh->mVertices[v].y; }
						if (mesh->mVertices[v].z < aabb.min.z) { aabb.min.z = mesh->mVertices[v].z; }

						if (mesh->mVertices[v].x > aabb.max.x) { aabb.max.x = mesh->mVertices[v].x; }
						if (mesh->mVertices[v].y > aabb.max.y) { aabb.max.y = mesh->mVertices[v].y; }
						if (mesh->mVertices[v].z > aabb.max.z) { aabb.max.z = mesh->mVertices[v].z; }
					}


					std::vector<unsigned short> indices;
					indices.reserve(mesh->mNumFaces * 3); //for mNumFaces triangles, we will have * 3 indices (each triangle consists of 3 vertices)

					for (unsigned int f = 0; f < mesh->mNumFaces; ++f) //looping through all faces in the mesh 
					{
						const aiFace &face = mesh->mFaces[f];
						for (unsigned int i = 0; i < face.mNumIndices; ++i) //storing the indices for each face
						{
							indices.push_back(face.mIndices[i]);
						}
					}

					meshAndData.mesh.loadFromData(vertices.data(), vertices.size() * sizeof(float),
							indices.data(), indices.size() * sizeof(unsigned short));


					if (scene->mMaterials)
					{

						//load the texture
						{
							auto &material = scene->mMaterials[mesh->mMaterialIndex];

							if (material)
							{
								aiString path = {};
								if (material->GetTexture(aiTextureType_DIFFUSE, 0, &path) == AI_SUCCESS)
								{
									auto rez = rootFile + "/" + path.C_Str();

									meshAndData.albedo.loadFromFile(rez.c_str());

									glBindTexture(GL_TEXTURE_2D, meshAndData.albedo.id);
									glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
									glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
								}

							}
						}

					};


					meshes.push_back(meshAndData);

				}

			}

		}
		else
		{
			std::cout << "Error loading: " << fullPath.c_str() << "\n";
		}

	}

	//clears everything
	importer.FreeScene();


}




void Model::render(MainShader &mainShader, Camera &camera, Transform &transform, glm::vec3 color
	,gl2d::Texture customTexture, int effect)
{

	glm::mat4 modelMatrix = transform.getModelMatrix();

	if (meshes.empty())
	{
		return;
	}

	mainShader.shader.bind(); //binding the shader program (vertex+fragment shader). After binding it, we can send uniform variables to the shaders.

	glUniformMatrix4fv(mainShader.u_viewProjectionMatrixLocation, 1,
		0, &(camera.getViewProjectionMatrix()[0][0])); //sending viewProj matrix to the vertex shader: 1=one matrix,0=dont transpose the matrix, glm::value_ptr->a pointer to the matrix data, converting glm::mat4 to a format that OpenGL can understand


	glUniformMatrix4fv(mainShader.u_modelMatrixLocation, 1, 0,
		&modelMatrix[0][0]);

	glUniform3f(mainShader.u_colorLocation, color.r, color.g, color.b);

	glUniform1i(mainShader.u_effect, effect);
	glUniform3f(mainShader.u_camPos, camera.pos.x, camera.pos.y, camera.pos.z);

	for (auto &m : meshes) 
	{
		glBindVertexArray(m.mesh.vaoID);


		auto texture = customTexture;
		if (texture.id == 0)
		{
			texture = m.albedo;
		}

		if (texture.id)
		{
			glActiveTexture(GL_TEXTURE0);
			glBindTexture(GL_TEXTURE_2D, texture.id);
			glUniform1i(mainShader.u_modelTexture, 0);
			glUniform1i(mainShader.u_hasTexture, 1);
		}
		else
		{
			glUniform1i(mainShader.u_hasTexture, 0);
		}

	
		glDrawElements(GL_TRIANGLES, m.mesh.vertexCount, GL_UNSIGNED_SHORT, 0); //GL_TRIANGLES->vertices will be grouped in sets of three to form triangles, m.mesh.vertexCount->number of vertices to be rendered, GL_UNSIGNED_SHORT->data type of the indices being used, 0-> drawing will start at the beginning of the buffer
	}

}

glm::mat4 Transform::getModelMatrix()
{
	glm::mat4 modelMatrix{1};

	glm::mat4 translation = glm::translate(glm::mat4{1.f}, pos);
	glm::mat4 rotation = glm::rotate(glm::mat4{1.f}, this->rotation.x, glm::vec3(1, 0, 0));
	rotation *= glm::rotate(glm::mat4{1.f}, this->rotation.y, glm::vec3(0, 1, 0));
	rotation *= glm::rotate(glm::mat4{1.f}, this->rotation.z, glm::vec3(0, 0, 1));
	glm::mat4 scale = glm::scale(glm::mat4{1.f}, this->scale);

	modelMatrix = (translation * rotation * scale);
	return modelMatrix;
}

Transform moveTransformTowards(Transform from, Transform to, float speed)
{
	Transform newTransform = from;

	float moveSpeed = 1;

	if (glm::distance(from.pos, to.pos) <= speed * moveSpeed * 0.02)
	{
		if (glm::distance(from.pos, to.pos) <= speed * moveSpeed * 0.002)
		{
			newTransform.pos = to.pos;
		}
		else
		{
			newTransform.pos += glm::normalize(to.pos - from.pos) * speed * moveSpeed * 0.002f;
		}
	}
	else
	{
		newTransform.pos += (to.pos - from.pos) * speed * moveSpeed;
	}


	float zoomSpeed = 1;
	if (glm::distance(from.scale, to.scale) <= speed * zoomSpeed * 0.02)
	{
		newTransform.scale = to.scale;
	}
	else
	{
		newTransform.scale += (to.scale - from.scale) * speed * zoomSpeed;
	}


	float rotateSpeed = 1;
	if (glm::distance(from.rotation, to.rotation) <= speed * rotateSpeed * 0.02)
	{
		if (glm::distance(from.rotation, to.rotation) <= speed * moveSpeed * 0.002)
		{
			newTransform.rotation = to.rotation;
		}
		else
		{
			newTransform.rotation += glm::normalize(to.rotation - from.rotation) * speed * rotateSpeed * 0.002f;
		}
	}
	else
	{
		newTransform.rotation += (to.rotation - from.rotation) * speed * rotateSpeed;
	}


	if (glm::isinf(newTransform.pos.x) || glm::isinf(newTransform.pos.y) || glm::isinf(newTransform.pos.z) ||
		glm::isnan(newTransform.pos.x) || glm::isnan(newTransform.pos.y) || glm::isnan(newTransform.pos.z) ||
		glm::isinf(newTransform.rotation.x) || glm::isinf(newTransform.rotation.y) || glm::isinf(newTransform.rotation.z) ||
		glm::isnan(newTransform.rotation.x) || glm::isnan(newTransform.rotation.y) || glm::isnan(newTransform.rotation.z)
		)
	{
		newTransform.pos = to.pos;
	}

	return newTransform;
}
