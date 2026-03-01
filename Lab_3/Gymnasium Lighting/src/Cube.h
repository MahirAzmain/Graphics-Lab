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
		vec3 ambient, vec3 diffuse, vec3 specular, float shininess) {
		this->xlen = xlen, this->ylen = ylen, this->zlen = zlen;
		this->ambient = ambient, this->diffuse = diffuse, this->specular = specular, this->shininess = shininess;
		this->generateData();
		this->bindData();
	}

	void drawColor(Shader& shader, mat4 model) const {

		shader.use();

		shader.setMat4("model", model);
		shader.setVec3("material.ambient", this->ambient);
		shader.setVec3("material.diffuse", this->diffuse);
		shader.setVec3("material.specular", this->specular);
		shader.setFloat("material.shininess", this->shininess);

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
		vertices.insert(vertices.end(), { -half_x, half_y, -half_z, 0.0f, 0.0f, -1.0f });
		vertices.insert(vertices.end(), { half_x, half_y, -half_z, 0.0f, 0.0f, -1.0f });
		vertices.insert(vertices.end(), { -half_x, -half_y, -half_z, 0.0f, 0.0f, -1.0f });
		vertices.insert(vertices.end(), { half_x, -half_y, -half_z, 0.0f, 0.0f, -1.0f });

		indices.insert(indices.end(), { idx + 0, idx + 2, idx + 3 });
		indices.insert(indices.end(), { idx + 3, idx + 1, idx + 0 });

		idx += 4;

		// front
		vertices.insert(vertices.end(), { -half_x, half_y, half_z, 0.0f, 0.0f, 1.0f });
		vertices.insert(vertices.end(), { half_x, half_y, half_z, 0.0f, 0.0f, 1.0f });
		vertices.insert(vertices.end(), { -half_x, -half_y, half_z, 0.0f, 0.0f, 1.0f });
		vertices.insert(vertices.end(), { half_x, -half_y, half_z, 0.0f, 0.0f, 1.0f });

		indices.insert(indices.end(), { idx + 0, idx + 2, idx + 3 });
		indices.insert(indices.end(), { idx + 3, idx + 1, idx + 0 });

		idx += 4;

		// left
		vertices.insert(vertices.end(), { -half_x, half_y, -half_z, -1.0f, 0.0f, 0.0f });
		vertices.insert(vertices.end(), { -half_x, half_y, half_z, -1.0f, 0.0f, 0.0f });
		vertices.insert(vertices.end(), { -half_x, -half_y, -half_z, -1.0f, 0.0f, 0.0f });
		vertices.insert(vertices.end(), { -half_x, -half_y, half_z, -1.0f, 0.0f, 0.0f });

		indices.insert(indices.end(), { idx + 0, idx + 2, idx + 3 });
		indices.insert(indices.end(), { idx + 3, idx + 1, idx + 0 });

		idx += 4;

		// right
		vertices.insert(vertices.end(), { half_x, half_y, -half_z, 1.0f, 0.0f, 0.0f });
		vertices.insert(vertices.end(), { half_x, half_y, half_z, 1.0f, 0.0f, 0.0f });
		vertices.insert(vertices.end(), { half_x, -half_y, -half_z, 1.0f, 0.0f, 0.0f });
		vertices.insert(vertices.end(), { half_x, -half_y, half_z, 1.0f, 0.0f, 0.0f });

		indices.insert(indices.end(), { idx + 0, idx + 2, idx + 3 });
		indices.insert(indices.end(), { idx + 3, idx + 1, idx + 0 });

		idx += 4;

		// top
		vertices.insert(vertices.end(), { -half_x, half_y, -half_z, 0.0f, 1.0f, 0.0f });
		vertices.insert(vertices.end(), { half_x, half_y, -half_z, 0.0f, 1.0f, 0.0f });
		vertices.insert(vertices.end(), { -half_x, half_y, half_z, 0.0f, 1.0f, 0.0f });
		vertices.insert(vertices.end(), { half_x, half_y, half_z, 0.0f, 1.0f, 0.0f });

		indices.insert(indices.end(), { idx + 0, idx + 2, idx + 3 });
		indices.insert(indices.end(), { idx + 3, idx + 1, idx + 0 });

		idx += 4;

		// bottom
		vertices.insert(vertices.end(), { -half_x, -half_y, -half_z, 0.0f, -1.0f, 0.0f });
		vertices.insert(vertices.end(), { half_x, -half_y, -half_z, 0.0f, -1.0f, 0.0f });
		vertices.insert(vertices.end(), { -half_x, -half_y, half_z, 0.0f, -1.0f, 0.0f });
		vertices.insert(vertices.end(), { half_x, -half_y, half_z, 0.0f, -1.0f, 0.0f });

		indices.insert(indices.end(), { idx + 0, idx + 2, idx + 3 });
		indices.insert(indices.end(), { idx + 3, idx + 1, idx + 0 });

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

		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, (int)(6 * sizeof(float)), (void*)(0 * sizeof(float)));
		glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, (int)(6 * sizeof(float)), (void*)(3 * sizeof(float)));

		glEnableVertexAttribArray(0);
		glEnableVertexAttribArray(1);

		glBindVertexArray(0);
		glBindBuffer(GL_ARRAY_BUFFER, 0);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
	}

	float xlen, ylen, zlen;

	vec3 ambient, diffuse, specular;
	float shininess;

	unsigned int VAO, VBO, EBO;

	vector<float> vertices;
	vector<unsigned int> indices;
};

#endif
