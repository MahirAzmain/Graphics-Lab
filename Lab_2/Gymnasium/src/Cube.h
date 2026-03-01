#ifndef CUBE_H
#define CUBE_H

#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "shader.h"

#include <vector>
#include <string>

using namespace std;
using namespace glm;

#define PI 3.1416

class Cube {
public:
	Cube() {

	}
	Cube(float xlen, float ylen, float zlen,
		vec3 ambient, vec3 diffuse, vec3 specular, float shininess,
		unsigned int texture0, unsigned int texture1, unsigned int texture2, unsigned int texture3, unsigned int texture4, unsigned int texture5) {
		this->xlen = xlen, this->ylen = ylen, this->zlen = zlen;
		this->ambient = ambient, this->diffuse = diffuse, this->specular = specular, this->shininess = shininess;
		this->texture0 = texture0, this->texture1 = texture1, this->texture2 = texture2, this->texture3 = texture3, this->texture4 = texture4, this->texture5 = texture5;
		this->generateData();
		this->bindData();
	}
	void drawTexture(Shader& shader, mat4 model) const {

		shader.use();

		shader.setMat4("model", model);

		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, this->texture0);

		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_2D, this->texture1);

		glActiveTexture(GL_TEXTURE2);
		glBindTexture(GL_TEXTURE_2D, this->texture2);

		glActiveTexture(GL_TEXTURE3);
		glBindTexture(GL_TEXTURE_2D, this->texture3);

		glActiveTexture(GL_TEXTURE4);
		glBindTexture(GL_TEXTURE_2D, this->texture4);

		glActiveTexture(GL_TEXTURE5);
		glBindTexture(GL_TEXTURE_2D, this->texture5);

		glBindVertexArray(VAO);

		glDrawElements(GL_TRIANGLES, textureCount0, GL_UNSIGNED_INT, (void*)0);

		glDrawElements(GL_TRIANGLES, textureCount1 - textureCount0, GL_UNSIGNED_INT, (void*)(textureCount0 * sizeof(unsigned int)));

		glDrawElements(GL_TRIANGLES, textureCount2 - textureCount1, GL_UNSIGNED_INT, (void*)(textureCount1 * sizeof(unsigned int)));

		glDrawElements(GL_TRIANGLES, textureCount3 - textureCount2, GL_UNSIGNED_INT, (void*)(textureCount2 * sizeof(unsigned int)));

		glDrawElements(GL_TRIANGLES, textureCount4 - textureCount3, GL_UNSIGNED_INT, (void*)(textureCount3 * sizeof(unsigned int)));

		glDrawElements(GL_TRIANGLES, textureCount5 - textureCount4, GL_UNSIGNED_INT, (void*)(textureCount4 * sizeof(unsigned int)));
		
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, 0);
		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_2D, 0);
		glActiveTexture(GL_TEXTURE2);
		glBindTexture(GL_TEXTURE_2D, 0);
		glActiveTexture(GL_TEXTURE3);
		glBindTexture(GL_TEXTURE_2D, 0);
		glActiveTexture(GL_TEXTURE4);
		glBindTexture(GL_TEXTURE_2D, 0);
		glActiveTexture(GL_TEXTURE5);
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
		float half_y = this->ylen / 2.0f;
		float half_z = this->zlen / 2.0f;

		unsigned int idx = 0;

		// back
		vertices.insert(vertices.end(), { -half_x, half_y, -half_z, 0.0f, 0.0f, -1.0f, 0.0f, 1.0f });
		vertices.insert(vertices.end(), { half_x, half_y, -half_z, 0.0f, 0.0f, -1.0f, 1.0f, 1.0f });
		vertices.insert(vertices.end(), { -half_x, -half_y, -half_z, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f });
		vertices.insert(vertices.end(), { half_x, -half_y, -half_z, 0.0f, 0.0f, -1.0f, 1.0f, 0.0f });

		indices.insert(indices.end(), { idx + 0, idx + 2, idx + 3 });
		indices.insert(indices.end(), { idx + 3, idx + 1, idx + 0 });

		idx += 4;
		textureCount0 = indices.size();

		// front
		vertices.insert(vertices.end(), { -half_x, half_y, half_z, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f });
		vertices.insert(vertices.end(), { half_x, half_y, half_z, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f });
		vertices.insert(vertices.end(), { -half_x, -half_y, half_z, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f });
		vertices.insert(vertices.end(), { half_x, -half_y, half_z, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f });

		indices.insert(indices.end(), { idx + 0, idx + 2, idx + 3 });
		indices.insert(indices.end(), { idx + 3, idx + 1, idx + 0 });

		idx += 4;
		textureCount1 = indices.size();

		// left
		vertices.insert(vertices.end(), { -half_x, half_y, -half_z, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f });
		vertices.insert(vertices.end(), { -half_x, half_y, half_z, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f });
		vertices.insert(vertices.end(), { -half_x, -half_y, -half_z, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f });
		vertices.insert(vertices.end(), { -half_x, -half_y, half_z, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f });

		indices.insert(indices.end(), { idx + 0, idx + 2, idx + 3 });
		indices.insert(indices.end(), { idx + 3, idx + 1, idx + 0 });

		idx += 4;
		textureCount2 = indices.size();

		// right
		vertices.insert(vertices.end(), { half_x, half_y, -half_z, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f });
		vertices.insert(vertices.end(), { half_x, half_y, half_z, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f });
		vertices.insert(vertices.end(), { half_x, -half_y, -half_z, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f });
		vertices.insert(vertices.end(), { half_x, -half_y, half_z, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f });

		indices.insert(indices.end(), { idx + 0, idx + 2, idx + 3 });
		indices.insert(indices.end(), { idx + 3, idx + 1, idx + 0 });

		idx += 4;
		textureCount3 = indices.size();

		// top
		vertices.insert(vertices.end(), { -half_x, half_y, -half_z, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f });
		vertices.insert(vertices.end(), { half_x, half_y, -half_z, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f });
		vertices.insert(vertices.end(), { -half_x, half_y, half_z, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f });
		vertices.insert(vertices.end(), { half_x, half_y, half_z, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f });

		indices.insert(indices.end(), { idx + 0, idx + 2, idx + 3 });
		indices.insert(indices.end(), { idx + 3, idx + 1, idx + 0 });

		idx += 4;
		textureCount4 = indices.size();

		// bottom
		vertices.insert(vertices.end(), { -half_x, -half_y, -half_z, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f });
		vertices.insert(vertices.end(), { half_x, -half_y, -half_z, 0.0f, -1.0f, 0.0f, 1.0f, 1.0f });
		vertices.insert(vertices.end(), { -half_x, -half_y, half_z, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f });
		vertices.insert(vertices.end(), { half_x, -half_y, half_z, 0.0f, -1.0f, 0.0f, 1.0f, 0.0f });

		indices.insert(indices.end(), { idx + 0, idx + 2, idx + 3 });
		indices.insert(indices.end(), { idx + 3, idx + 1, idx + 0 });

		idx += 4;
		textureCount5 = indices.size();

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

	float xlen, ylen, zlen;

	vec3 ambient, diffuse, specular;
	float shininess;

	unsigned int texture0, texture1, texture2, texture3, texture4, texture5;

	unsigned int textureCount0, textureCount1, textureCount2, textureCount3, textureCount4, textureCount5;

	unsigned int VAO, VBO, EBO;

	vector<float> coordinates;
	vector<float> normals;
	vector<float> textureCoordinates;

	vector<float> vertices;
	vector<unsigned int> indices;
};

#endif
