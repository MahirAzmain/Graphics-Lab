#ifndef DOOR_H
#define DOOR_H

#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "shader.h"
#include "Rectangle.h"
#include "Cube.h"

#include <vector>
#include <string>
#include <cmath>

using namespace std;
using namespace glm;

class Door {
public:
	Door() {}
	
	Door(vec3 ambient, vec3 diffuse, vec3 specular, float shininess) {
		this->ambient = ambient;
		this->diffuse = diffuse;
		this->specular = specular;
		this->shininess = shininess;
		this->openAngle = 0.0f;
		
		// Door frame (wood brown color)
		vec3 frameAmbient = vec3(0.6f, 0.4f, 0.2f);
		vec3 frameDiffuse = vec3(0.8f, 0.6f, 0.4f);
		vec3 frameSpecular = vec3(0.3f, 0.3f, 0.3f);
		

		// Door panel (lighter color)
		doorPanel = Rectangle(2.0f, 0.85f, ambient, diffuse, specular, shininess, 0, 1.0f, 1.0f);
	}
	
	void setOpenAngle(float angle) {
		// Clamp angle between 0 and 90 degrees
		this->openAngle = fmin(fmax(angle, 0.0f), 90.0f);
	}
	
	float getOpenAngle() const {
		return this->openAngle;
	}
	
	void draw(Shader& shader, mat4 model) const {
        

		// Door panel - rotates on Y axis (hinges on right side)
		mat4 panelModel = model;
		panelModel = translate(panelModel, vec3(0.5f, 0.0f, 0.0f));  // Move to hinge position
		panelModel = rotate(panelModel, radians(this->openAngle), vec3(1.0f, 0.0f, 0.0f));  // Rotate around Y axis
		panelModel = translate(panelModel, vec3(-0.95f, 0.0f, 0.05f));  // Move back and forward
		doorPanel.drawColor(shader, panelModel);
	}

private:

	Rectangle doorPanel;
	

	vec3 ambient;
	vec3 diffuse;
	vec3 specular;
	float shininess;
	float openAngle;
};

#endif



