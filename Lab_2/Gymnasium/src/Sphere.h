#ifndef SPHERE_H
#define SPHERE_H

#include <glad/glad.h>
#include <iostream>
#include <vector>
#include <glm/glm.hpp>
#include "shader.h"

using namespace std;
using namespace glm;

#define PI 3.1416

class Sphere
{
public:
	Sphere(float radius, float stackCount, float sectorCount,
		vec3 ambient, vec3 diffuse, vec3 specular, float shininess, 
		unsigned int texture0, unsigned int texture1)
	{
		this->radius = radius;

		this->stackCount = stackCount;
		this->sectorCount = sectorCount;

		this->texture0 = texture0;
		this->texture1 = texture1;

		this->ambient = ambient;
		this->diffuse = diffuse;
		this->specular = specular;
		this->shininess = shininess;

		this->generateCoordinates_Normals_TextureCoordinates();
		this->generateVertices();
		this->generateIndices();

		glGenVertexArrays(1, &materialVAO);
		glBindVertexArray(materialVAO);

		glGenBuffers(1, &VBO);
		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		glBufferData(GL_ARRAY_BUFFER, this->getVertexArraySize(), this->getVertexArray(), GL_STATIC_DRAW);

		glGenBuffers(1, &EBO);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, this->getIndexArraySize(), this->getIndexArray(), GL_STATIC_DRAW);

		glEnableVertexAttribArray(0);
		glEnableVertexAttribArray(1);
		glEnableVertexAttribArray(2);

		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, this->getStride(), (void*)0);
		glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, this->getStride(), (void*)(3 * sizeof(float)));
		glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, this->getStride(), (void*)(6 * sizeof(float)));

		glBindVertexArray(0);
		glBindBuffer(GL_ARRAY_BUFFER, 0);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
	}
	~Sphere()
	{
		glDeleteVertexArrays(1, &materialVAO);
		glDeleteBuffers(1, &VBO);
		glDeleteBuffers(1, &EBO);
	}
	void drawWithColor()
	{
		// Unused legacy stub
	}
	void drawColor(Shader& shader, mat4 model)
	{
		shader.use();
		shader.setVec3("drawColor", this->ambient);
		shader.setMat4("model", model);
		
		// Set material properties for lighting shader
		shader.setVec3("materialAmbient", this->ambient);
		shader.setVec3("materialDiffuse", this->diffuse);
		shader.setVec3("materialSpecular", this->specular);
		shader.setFloat("materialShininess", this->shininess);
		shader.setVec3("emissiveColor", vec3(0.0f, 0.0f, 0.0f));
		
		glBindVertexArray(materialVAO);
		glDrawElements(GL_TRIANGLES, this->getIndexArrayCount(), GL_UNSIGNED_INT, (void*)0);
	}
	void drawTexture(Shader& shader, mat4 model)
	{
		shader.use();

		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, this->texture0);

		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, this->texture1);

		shader.setInt("material.diffuse", 0);
		shader.setInt("material.specular", 0);
		shader.setFloat("material.shininess", this->shininess);

		shader.setMat4("model", model);

		glBindVertexArray(materialVAO);
		glDrawElements(GL_TRIANGLES, this->getIndexArrayCount(), GL_UNSIGNED_INT, (void*)0);

		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, 0);

		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_2D, 0);
	}
private:
	unsigned int getStride()
	{
		return 8 * sizeof(float);
	}
	unsigned int getVertexArraySize()
	{
		return vertices.size() * sizeof(float);
	}
	float* getVertexArray()
	{
		return vertices.data();
	}
	unsigned int getIndexArraySize()
	{
		return indices.size() * sizeof(unsigned int);
	}
	unsigned int getIndexArrayCount()
	{
		return indices.size();
	}
	unsigned int* getIndexArray()
	{
		return indices.data();
	}
	void generateCoordinates_Normals_TextureCoordinates()
	{
		for (int stackStep = 0; stackStep <= this->stackCount; ++stackStep)
		{
			for (int sectorStep = 0; sectorStep <= this->sectorCount; ++sectorStep)
			{
				float phi = PI / 2.0f - PI * stackStep / this->stackCount;
				float theta = 2.0f * PI * sectorStep / this->sectorCount;

				float x = this->radius * cosf(phi) * cosf(theta);
				float y = this->radius * sinf(phi);
				float z = this->radius * cosf(phi) * sinf(theta);

				coordinates.push_back(x);
				coordinates.push_back(y);
				coordinates.push_back(z);

				float nx = x / this->radius;
				float ny = y / this->radius;
				float nz = z / this->radius;

				normals.push_back(nx);
				normals.push_back(ny);
				normals.push_back(nz);

				float s = (float)sectorStep / sectorCount;
				float t = 1.0f - (float)stackStep / stackCount;

				textureCoordinates.push_back(s);
				textureCoordinates.push_back(t);
			}
		}
	}

	void generateVertices()
	{
		int count = (this->coordinates).size();

		for (int i = 0, j = 0; i < count; i += 3, j += 2)
		{
			vertices.push_back(coordinates[i]);
			vertices.push_back(coordinates[i + 1]);
			vertices.push_back(coordinates[i + 2]);

			vertices.push_back(normals[i]);
			vertices.push_back(normals[i + 1]);
			vertices.push_back(normals[i + 2]);

			vertices.push_back(textureCoordinates[j]);
			vertices.push_back(textureCoordinates[j + 1]);
		}
	}

	void generateIndices()
	{
		int k1, k2;
		for (int stackStep = 0; stackStep < this->stackCount; ++stackStep)
		{
			k1 = stackStep * (sectorCount + 1);
			k2 = k1 + (sectorCount + 1);
			for (int sectorStep = 0; sectorStep < this->sectorCount; ++sectorStep, ++k1, ++k2)
			{
				if (stackStep != 0)
				{
					indices.push_back(k1);
					indices.push_back(k2);
					indices.push_back(k1 + 1);
				}
				if (stackStep != (this->stackCount) - 1)
				{
					indices.push_back(k1 + 1);
					indices.push_back(k2);
					indices.push_back(k2 + 1);
				}
			}
		}
	}

	float radius;

	int stackCount;
	int sectorCount;

	unsigned int texture0, texture1;

	vec3 ambient;
	vec3 diffuse;
	vec3 specular;
	float shininess;

	unsigned int colorVAO, materialVAO, textureVAO;
	unsigned int VBO;
	unsigned int EBO;

	vector<float> coordinates;
	vector<float> normals;
	vector<float> textureCoordinates;

	vector<float> vertices;

	vector<unsigned int> indices;
};
#endif
