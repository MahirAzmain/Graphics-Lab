#ifndef CYLINDER_H
#define CYLINDER_H

#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "shader.h"

#include <vector>
#include <string>

using namespace std;
using namespace glm;

#define PI 3.1416

class Cylinder {
public:
	float topRadius;
	float baseRadius;
	float height;
	float stackCount;
	float sectorCount;
	vec3 ambient;
	vec3 diffuse;
	vec3 specular;
	float shininess;

	vector<float> vertices;
	vector<unsigned int> indices;

	GLuint VAO;
	GLuint VBO;
	GLuint EBO;

	Cylinder() {

	}
	Cylinder(float topRadius, float baseRadius, float height,
		float stackCount, float sectorCount,
		vec3 ambient, vec3 diffuse, vec3 specular, float shininess) {
		this->topRadius = topRadius, this->baseRadius = baseRadius, this->height = height;
		this->stackCount = stackCount, this->sectorCount = sectorCount;
		this->ambient = ambient, this->diffuse = diffuse, this->specular = specular, this->shininess = shininess;
		this->generateData();
		this->bindData();
	}

	void drawColor(Shader& shader, mat4 model) const {

		shader.use();

		glUniformMatrix4fv(glGetUniformLocation(shader.ID, "model"), 1, GL_FALSE, value_ptr(model));
		glUniform3f(glGetUniformLocation(shader.ID, "material.ambient"), ambient.x, ambient.y, ambient.z);
		glUniform3f(glGetUniformLocation(shader.ID, "material.diffuse"), diffuse.x, diffuse.y, diffuse.z);
		glUniform3f(glGetUniformLocation(shader.ID, "material.specular"), specular.x, specular.y, specular.z);
		glUniform1f(glGetUniformLocation(shader.ID, "material.shininess"), shininess);

		glBindVertexArray(VAO);
		glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);
	}
	
	void initializeCylinder(float topRadius, float baseRadius, float height, float stackCount, float sectorCount,
		vec3 ambient, vec3 diffuse, vec3 specular, float shininess) {

		this->topRadius = topRadius;
		this->baseRadius = baseRadius;
		this->height = height;
		this->stackCount = stackCount;
		this->sectorCount = sectorCount;
		this->ambient = ambient;
		this->diffuse = diffuse;
		this->specular = specular;
		this->shininess = shininess;

		this->generateData();
		this->bindData();
	}

private:
	void updateNormal(unsigned int idx1, unsigned int idx2, unsigned int idx3) {

		float x1 = vertices[idx1 * 6], y1 = vertices[idx1 * 6 + 1], z1 = vertices[idx1 * 6 + 2];
		float x2 = vertices[idx2 * 6], y2 = vertices[idx2 * 6 + 1], z2 = vertices[idx2 * 6 + 2];
		float x3 = vertices[idx3 * 6], y3 = vertices[idx3 * 6 + 1], z3 = vertices[idx3 * 6 + 2];

		float v12x = x2 - x1;
		float v12y = y2 - y1;
		float v12z = z2 - z1;

		float v13x = x3 - x1;
		float v13y = y3 - y1;
		float v13z = z3 - z1;

		float nx = v12y * v13z - v12z * v13y;
		float ny = v12z * v13x - v12x * v13z;
		float nz = v12x * v13y - v12y * v13x;

		float length = sqrtf(nx * nx + ny * ny + nz * nz);

		nx /= length;
		ny /= length;
		nz /= length;

		vertices[idx1 * 6 + 3] = -nx, vertices[idx1 * 6 + 4] = -ny, vertices[idx1 * 6 + 5] = -nz;

		float v21x = x1 - x2;
		float v21y = y1 - y2;
		float v21z = z1 - z2;

		float v23x = x3 - x2;
		float v23y = y3 - y2;
		float v23z = z3 - z2;

		float nx2 = v23y * v21z - v23z * v21y;
		float ny2 = v23z * v21x - v23x * v21z;
		float nz2 = v23x * v21y - v23y * v21x;

		float length2 = sqrtf(nx2 * nx2 + ny2 * ny2 + nz2 * nz2);

		nx2 /= length2;
		ny2 /= length2;
		nz2 /= length2;

		vertices[idx2 * 6 + 3] = -nx2, vertices[idx2 * 6 + 4] = -ny2, vertices[idx2 * 6 + 5] = -nz2;
	}
	void generateData()
	{
		for (int i = 0; i <= this->stackCount; i++)
		{
			float y = (this->height / 2.0f) - (float)i / this->stackCount * this->height;
			float radius = this->topRadius + (float)i / this->stackCount * (this->baseRadius - this->topRadius);

			float ny = 0.0f;

			for (int j = 0; j <= this->sectorCount; ++j)
			{
				float sectorAngle = (float)j / this->sectorCount * 2 * PI;

				float x = radius * cosf(sectorAngle);
				float z = radius * sinf(sectorAngle);

				float nx = cosf(sectorAngle);
				float nz = sinf(sectorAngle);

				vertices.insert(vertices.end(), { x, y, z, nx, ny, nz } );
			}
		}

		vector<float> topCircle;
		vector<float> baseCircle;
		for (int i = 0; i <= this->stackCount; i++)
		{
			float y = (this->height / 2.0f) - (float)i / this->stackCount * this->height;
			float radius = this->topRadius + (float)i / this->stackCount * (this->baseRadius - this->topRadius);

			for (int j = 0; j <= this->sectorCount; j++)
			{
				float sectorAngle = (float)j / this->sectorCount * 2 * PI;

				float x = radius * cosf(sectorAngle);
				float z = radius * sinf(sectorAngle);

				if (i == 0)
				{
					topCircle.push_back(x), topCircle.push_back(y), topCircle.push_back(z);
					topCircle.push_back(0.0f), topCircle.push_back(1.0f), topCircle.push_back(0.0f);
				}
				else if (i == this->stackCount)
				{
					baseCircle.push_back(x), baseCircle.push_back(y), baseCircle.push_back(z);
					baseCircle.push_back(0.0f), baseCircle.push_back(-1.0f), baseCircle.push_back(0.0f);
				}
			}
		}

		for (auto a : topCircle)
		{
			vertices.push_back(a);
		}
		for (auto a : baseCircle)
		{
			vertices.push_back(a);
		}

		vertices.insert(vertices.end(), { 0.0f, this->height / 2.0f, 0.0f, 0.0f, 1.0f, 0.f });
		vertices.insert(vertices.end(), { 0.0f, -(this->height / 2.0f), 0.0f, 0.0f, -1.0f, 0.f });

		for (int i = 0; i < this->stackCount; ++i)
		{
			int k1 = i * (this->sectorCount + 1), k2 = k1 + (this->sectorCount + 1);
			for (int j = 0; j < this->sectorCount; ++j, ++k1, ++k2)
			{
				indices.push_back(k1), indices.push_back(k2), indices.push_back(k2 + 1);
				indices.push_back(k2 + 1), indices.push_back(k1 + 1), indices.push_back(k1);

				if (i != 0)
				{
					updateNormal(k1, k2, k2 + 1);
					updateNormal(k2 + 1, k1 + 1, k1);
				}
			}
		}

		// top Circle
		int k = (this->stackCount + 1) * (this->sectorCount + 1);
		int center = (this->stackCount + 3) * (this->sectorCount + 1);

		for (int i = 0; i < this->sectorCount; ++i, ++k)
		{
			indices.push_back(center), indices.push_back(k), indices.push_back(k + 1);
		}

		// base Circle
		k = (this->stackCount + 2) * (this->sectorCount + 1);
		center = center + 1;

		for (int i = 0; i < this->sectorCount; ++i, ++k)
		{
			indices.push_back(center), indices.push_back(k), indices.push_back(k + 1);
		}
	}
	void bindData()
	{
		glGenVertexArrays(1, &VAO);
		glBindVertexArray(VAO);

		glGenBuffers(1, &VBO);
		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		glBufferData(GL_ARRAY_BUFFER, this->vertices.size() * sizeof(float),
			this->vertices.data(), GL_STATIC_DRAW);

		glGenBuffers(1, &EBO);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, this->indices.size() * sizeof(unsigned int),
			this->indices.data(), GL_STATIC_DRAW);

		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
		glEnableVertexAttribArray(0);

		glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
		glEnableVertexAttribArray(1);

		glBindBuffer(GL_ARRAY_BUFFER, 0);

		glBindVertexArray(0);
	}
};

#endif
