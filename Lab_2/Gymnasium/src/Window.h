#ifndef WINDOW_H
#define WINDOW_H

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

class Window {
public:
	Window() {}
	
	Window(vec3 ambient, vec3 diffuse, vec3 specular, float shininess) {
		this->ambient = ambient;
		this->diffuse = diffuse;
		this->specular = specular;
		this->shininess = shininess;
		this->openAngle = 0.0f;
		
		// Window frame (dark gray metal)
		vec3 frameAmbient = vec3(0.2f, 0.2f, 0.2f);
		vec3 frameDiffuse = vec3(0.4f, 0.4f, 0.4f);
		vec3 frameSpecular = vec3(0.6f, 0.6f, 0.6f);
		
		// Initialize frame components
		windowFrame_left = Rectangle(0.1f, 1.8f, frameAmbient, frameDiffuse, frameSpecular, 64.0f, 0, 1.0f, 1.0f);
		windowFrame_right = Rectangle(0.1f, 1.8f, frameAmbient, frameDiffuse, frameSpecular, 64.0f, 0, 1.0f, 1.0f);
		
		// Window vertical divider
		windowFrame_mid = Rectangle(0.08f, 1.8f, frameAmbient, frameDiffuse, frameSpecular, 64.0f, 0, 1.0f, 1.0f);
		
		// Window panes (light blue glass color)
		vec3 glassAmbient = vec3(0.3f, 0.7f, 1.0f);
		vec3 glassDiffuse = vec3(0.5f, 0.8f, 1.0f);
		vec3 glassSpecular = vec3(0.9f, 0.9f, 0.9f);
		
		windowPane_left = Rectangle(0.85f, 1.7f, glassAmbient, glassDiffuse, glassSpecular, 128.0f, 0, 1.0f, 1.0f);
		windowPane_right = Rectangle(0.85f, 1.7f, glassAmbient, glassDiffuse, glassSpecular, 128.0f, 0, 1.0f, 1.0f);
	}
	
	void setOpenAngle(float angle) {
		// Clamp angle between 0 and 45 degrees for window
		this->openAngle = fmin(fmax(angle, 0.0f), 180.0f);
	}
	
	float getOpenAngle() const {
		return this->openAngle;
	}
	
	void draw(Shader& shader, mat4 model) const {

		// Window frame - left
		mat4 frameLeftModel = translate(model, vec3(-0.95f, 0.0f, 0.0f));
		windowFrame_left.drawColor(shader, frameLeftModel);
		
		// Window frame - right
		mat4 frameRightModel = translate(model, vec3(0.95f, 0.0f, 0.0f));
		windowFrame_right.drawColor(shader, frameRightModel);
		
		// Window divider
		mat4 frameMidModel = translate(model, vec3(0.0f, 0.0f, 0.0f));
		windowFrame_mid.drawColor(shader, frameMidModel);
		
		// Window panes - both swing outward on Y axis (opening)
		mat4 paneLeftModel = model;
		paneLeftModel = translate(paneLeftModel, vec3(-0.45f, 0.0f, 0.05f));  // Position at hinge
		paneLeftModel = rotate(paneLeftModel, radians(-this->openAngle), vec3(0.0f, 1.0f, 0.0f));  // Rotate outward
		windowPane_left.drawColor(shader, paneLeftModel);
		
		mat4 paneRightModel = model;
		paneRightModel = translate(paneRightModel, vec3(0.45f, 0.0f, 0.05f));  // Position at hinge
		paneRightModel = rotate(paneRightModel, radians(this->openAngle), vec3(0.0f, 1.0f, 0.0f));  // Rotate outward
		windowPane_right.drawColor(shader, paneRightModel);
	}

private:
	Rectangle windowFrame_left;
	Rectangle windowFrame_right;
	Rectangle windowFrame_mid;
	Rectangle windowPane_left;
	Rectangle windowPane_right;
	
	vec3 ambient;
	vec3 diffuse;
	vec3 specular;
	float shininess;
	float openAngle;
};

#endif
