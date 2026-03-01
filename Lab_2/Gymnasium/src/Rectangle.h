#ifndef RECTANGLE_H
#define RECTANGLE_H

#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "shader.h"

#include <vector>
#include <string>

using namespace std;
using namespace glm;

#define PI 3.1416

class Rectangle {
public:
	Rectangle() {

	}
	Rectangle(float xlen, float zlen,
		vec3 ambient, vec3 diffuse, vec3 specular, float shininess,
		unsigned int texture0, float textureMaxX, float textureMaxZ) {
		this->xlen = xlen, this->zlen = zlen;
		this->ambient = ambient, this->diffuse = diffuse, this->specular = specular, this->shininess = shininess;
		this->texture0 = texture0;
		this->textureMaxX = textureMaxX, this->textureMaxZ = textureMaxZ;
		this->generateData();
		this->bindData();
	}
	void drawTexture(Shader& shader, mat4 model) const {

		shader.use();

		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, this->texture0);

		shader.setMat4("model", model);
		// No Phong properties used

		glBindVertexArray(VAO);

		glDrawElements(GL_TRIANGLES, this->indices.size(), GL_UNSIGNED_INT, (void*)0);

		glBindTexture(GL_TEXTURE_2D, 0);
		glBindVertexArray(0);
		glUseProgram(0);
	}
	void drawColor(Shader& shader, mat4 model) const {

		shader.use();

		shader.setMat4("model", model);
		shader.setVec3("drawColor", this->ambient);
		
		// Set material properties for lighting shader
		shader.setVec3("materialAmbient", this->ambient);
		shader.setVec3("materialDiffuse", this->diffuse);
		shader.setVec3("materialSpecular", this->specular);
		shader.setFloat("materialShininess", this->shininess);
		shader.setVec3("emissiveColor", vec3(0.0f, 0.0f, 0.0f));

		glBindVertexArray(VAO);

		glDrawElements(GL_TRIANGLES, this->indices.size(), GL_UNSIGNED_INT, (void*)0);

		glBindTexture(GL_TEXTURE_2D, 0);
		glBindVertexArray(0);
		glUseProgram(0);
	}
private:
	void generateData()
	{
		float half_x = this->xlen / 2.0f;
		float half_z = this->zlen / 2.0f;

		int countX = xlen / 0.1f;
		int countZ = zlen / 0.1f;

		for (int countx = 0; countx <= countX; ++countx) {
			for (int countz = 0; countz <= countZ; ++countz) {
				float x = -half_x + countx * 0.1f;
				float z = -half_z + countz * 0.1f;

				float s = 1.0f * countx / countX * this->textureMaxX;
				float t = 1.0f * countz / countZ * this->textureMaxZ;

				coordinates.insert(coordinates.end(), { x, 0.0f, z });
				normals.insert(normals.end(), { 0.0f, 1.0f, 0.0f });
				textureCoordinates.insert(textureCoordinates.end(), { s, t });
			}
		}

		for (unsigned int i = 0, j = 0; i < coordinates.size(); i += 3, j += 2)
		{
			vertices.insert(vertices.end(), { 
				coordinates[i], coordinates[i + 1], coordinates[i + 2],
				normals[i], normals[i + 1], normals[i + 2], 
				textureCoordinates[j], textureCoordinates[j + 1] });
		}

		unsigned int k1, k2;
		for (int countx = 0; countx < countX; ++countx) {
			k1 = countx * (countZ + 1);
			k2 = k1 + (countZ + 1);
			for (int countz = 0; countz < countZ; ++countz, ++k1, ++k2) {
				indices.insert(indices.end(), { k1 + 1, k1, k2 });
				indices.insert(indices.end(), { k2, k2 + 1, k1 + 1 });
			}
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

		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, (int)(8 * sizeof(float)), (void*)(0 * sizeof(float)));
		glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, (int)(8 * sizeof(float)), (void*)(3 * sizeof(float)));
		glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, (int)(8 * sizeof(float)), (void*)(6 * sizeof(float)));

		glEnableVertexAttribArray(0);
		glEnableVertexAttribArray(1);
		glEnableVertexAttribArray(2);

		glBindVertexArray(0);
		glBindBuffer(GL_ARRAY_BUFFER, 0);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
	}

	float xlen, zlen;
	vec3 ambient, diffuse, specular;
	float shininess;
	unsigned int texture0;
	float textureMaxX, textureMaxZ;

	unsigned int VAO, VBO, EBO;

	vector<float> coordinates;
	vector<float> normals;
	vector<float> textureCoordinates;

	vector<float> vertices;
	vector<unsigned int> indices;
};

#endif
