#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <vector>
#include <cmath>

using namespace std;
using namespace glm;

// Simple Shader class
class Shader {
public:
    unsigned int ID;
    
    Shader(const char* vertexPath, const char* fragmentPath) {
        // Simple shader source code
        const char* vertexCode = R"(
            #version 330 core
            layout (location = 0) in vec3 aPos;
            layout (location = 1) in vec3 aNormal;
            
            out vec3 FragPos;
            out vec3 Normal;
            
            uniform mat4 model;
            uniform mat4 view;
            uniform mat4 projection;
            
            void main() {
                FragPos = vec3(model * vec4(aPos, 1.0));
                Normal = mat3(transpose(inverse(model))) * aNormal;
                gl_Position = projection * view * vec4(FragPos, 1.0);
            }
        )";
        
        const char* fragmentCode = R"(
            #version 330 core
            in vec3 FragPos;
            in vec3 Normal;
            
            out vec4 FragColor;
            
            uniform vec3 objectColor;
            uniform vec3 lightColor;
            uniform vec3 lightPos;
            uniform vec3 viewPos;
            uniform bool lightOn;
            
            void main() {
                // Ambient
                float ambientStrength = 0.1;
                vec3 ambient = ambientStrength * lightColor;
                
                // Diffuse
                vec3 norm = normalize(Normal);
                vec3 lightDir = normalize(lightPos - FragPos);
                float diff = max(dot(norm, lightDir), 0.0);
                vec3 diffuse = diff * lightColor;
                
                // Specular
                float specularStrength = 0.5;
                vec3 viewDir = normalize(viewPos - FragPos);
                vec3 reflectDir = reflect(-lightDir, norm);
                float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
                vec3 specular = specularStrength * spec * lightColor;
                
                vec3 result;
                if (lightOn) {
                    result = (ambient + diffuse + specular) * objectColor;
                } else {
                    result = objectColor * 0.3; // Dim color when light is off
                }
                
                FragColor = vec4(result, 1.0);
            }
        )";
        
        // Compile shaders
        unsigned int vertex, fragment;
        
        // Vertex shader
        vertex = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertex, 1, &vertexCode, NULL);
        glCompileShader(vertex);
        checkCompileErrors(vertex, "VERTEX");
        
        // Fragment shader
        fragment = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragment, 1, &fragmentCode, NULL);
        glCompileShader(fragment);
        checkCompileErrors(fragment, "FRAGMENT");
        
        // Shader Program
        ID = glCreateProgram();
        glAttachShader(ID, vertex);
        glAttachShader(ID, fragment);
        glLinkProgram(ID);
        checkCompileErrors(ID, "PROGRAM");
        
        glDeleteShader(vertex);
        glDeleteShader(fragment);
    }
    
    void use() {
        glUseProgram(ID);
    }
    
    void setMat4(const std::string &name, const glm::mat4 &mat) const {
        glUniformMatrix4fv(glGetUniformLocation(ID, name.c_str()), 1, GL_FALSE, &mat[0][0]);
    }
    
    void setVec3(const std::string &name, const glm::vec3 &value) const {
        glUniform3fv(glGetUniformLocation(ID, name.c_str()), 1, &value[0]);
    }
    
    void setBool(const std::string &name, bool value) const {
        glUniform1i(glGetUniformLocation(ID, name.c_str()), (int)value);
    }
    
    void setFloat(const std::string &name, float value) const {
        glUniform1f(glGetUniformLocation(ID, name.c_str()), value);
    }
    
private:
    void checkCompileErrors(unsigned int shader, std::string type) {
        int success;
        char infoLog[1024];
        if (type != "PROGRAM") {
            glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
            if (!success) {
                glGetShaderInfoLog(shader, 1024, NULL, infoLog);
                std::cout << "ERROR::SHADER_COMPILATION_ERROR of type: " << type << "\n" << infoLog << std::endl;
            }
        } else {
            glGetProgramiv(shader, GL_LINK_STATUS, &success);
            if (!success) {
                glGetProgramInfoLog(shader, 1024, NULL, infoLog);
                std::cout << "ERROR::PROGRAM_LINKING_ERROR of type: " << type << "\n" << infoLog << std::endl;
            }
        }
    }
};

// Camera Class
class Camera {
public:
    glm::vec3 Position;
    glm::vec3 Front;
    glm::vec3 Up;
    glm::vec3 Right;
    glm::vec3 WorldUp;
    
    float Yaw;
    float Pitch;
    float Roll;
    
    float MovementSpeed;
    float MouseSensitivity;
    float Zoom;
    
    enum Movement {
        FORWARD,
        BACKWARD,
        LEFT,
        RIGHT,
        UP,
        DOWN,
        YAW_LEFT,
        YAW_RIGHT,
        PITCH_UP,
        PITCH_DOWN,
        ROLL_LEFT,
        ROLL_RIGHT
    };
    
    Camera(glm::vec3 position = glm::vec3(5.0f, 3.0f, 4.0f), 
           glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f), 
           float yaw = -90.0f, float pitch = 0.0f)
        : Front(glm::vec3(0.0f, 0.0f, -1.0f)), 
          MovementSpeed(5.0f), 
          MouseSensitivity(0.1f), 
          Zoom(45.0f) {
        Position = position;
        WorldUp = up;
        Yaw = yaw;
        Pitch = pitch;
        Roll = 0.0f;
        updateCameraVectors();
    }
    
    glm::mat4 GetViewMatrix() {
        return glm::lookAt(Position, Position + Front, Up);
    }
    
    void ProcessKeyboard(int direction, float deltaTime) {
        float velocity = MovementSpeed * deltaTime;
        
        if (direction == FORWARD)
            Position += Front * velocity;
        if (direction == BACKWARD)
            Position -= Front * velocity;
        if (direction == LEFT)
            Position -= Right * velocity;
        if (direction == RIGHT)
            Position += Right * velocity;
        if (direction == UP)
            Position += Up * velocity;
        if (direction == DOWN)
            Position -= Up * velocity;
        if (direction == YAW_LEFT)
            Yaw -= 50.0f * deltaTime;
        if (direction == YAW_RIGHT)
            Yaw += 50.0f * deltaTime;
        if (direction == PITCH_UP)
            Pitch += 50.0f * deltaTime;
        if (direction == PITCH_DOWN)
            Pitch -= 50.0f * deltaTime;
        if (direction == ROLL_LEFT)
            Roll -= 50.0f * deltaTime;
        if (direction == ROLL_RIGHT)
            Roll += 50.0f * deltaTime;
        
        if (Pitch > 89.0f) Pitch = 89.0f;
        if (Pitch < -89.0f) Pitch = -89.0f;
        
        updateCameraVectors();
    }
    
    void ProcessMouseMovement(float xoffset, float yoffset, bool constrainPitch = true) {
        xoffset *= MouseSensitivity;
        yoffset *= MouseSensitivity;
        
        Yaw += xoffset;
        Pitch += yoffset;
        
        if (constrainPitch) {
            if (Pitch > 89.0f) Pitch = 89.0f;
            if (Pitch < -89.0f) Pitch = -89.0f;
        }
        
        updateCameraVectors();
    }
    
    void ProcessMouseScroll(float yoffset) {
        Zoom -= yoffset;
        if (Zoom < 1.0f) Zoom = 1.0f;
        if (Zoom > 90.0f) Zoom = 90.0f;
    }
    
private:
    void updateCameraVectors() {
        glm::vec3 front;
        front.x = cos(glm::radians(Yaw)) * cos(glm::radians(Pitch));
        front.y = sin(glm::radians(Pitch));
        front.z = sin(glm::radians(Yaw)) * cos(glm::radians(Pitch));
        Front = glm::normalize(front);
        
        Right = glm::normalize(glm::cross(Front, WorldUp));
        Up = glm::normalize(glm::cross(Right, Front));
        
        // Apply roll rotation
        if (Roll != 0.0f) {
            glm::mat4 rollMatrix = glm::rotate(glm::mat4(1.0f), glm::radians(Roll), Front);
            Up = glm::vec3(rollMatrix * glm::vec4(Up, 0.0f));
            Right = glm::normalize(glm::cross(Front, Up));
        }
    }
};

// Function prototypes
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
void processInput(GLFWwindow* window);
void drawCube(Shader& shader, glm::mat4 model, glm::vec3 color);
void drawRectangle(Shader& shader, glm::mat4 model, glm::vec3 color, float width, float height, float depth);
void drawCylinder(Shader& shader, glm::mat4 model, glm::vec3 color, float radius, float height);
void drawSphere(Shader& shader, glm::mat4 model, glm::vec3 color, float radius);
void drawRoom(Shader& shader);
void drawFan(Shader& shader);
void drawDoor(Shader& shader);
void drawWindow(Shader& shader);
void drawLightSource(Shader& shader);
void drawTreadmill(Shader& shader, glm::mat4 model, bool isActive);
void drawExerciseBike(Shader& shader, glm::mat4 model, bool isActive);
void drawBenchPress(Shader& shader, glm::mat4 model, bool isActive);
void drawDumbbellRack(Shader& shader, glm::mat4 model);
void drawWeightPlates(Shader& shader, glm::mat4 model);
void drawPullUpBar(Shader& shader, glm::mat4 model);
void setupCube();

// Window settings
const unsigned int SCR_WIDTH = 1920;
const unsigned int SCR_HEIGHT = 1080;

// Global variables
Camera camera(glm::vec3(10.0f, 5.0f, 15.0f));
float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;
float deltaTime = 0.0f;
float lastFrame = 0.0f;

// Feature control variables
bool lightOn = true;
bool fanRotating = false;
float fanRotationAngle = 0.0f;
float fanRotationSpeed = 1.0f;
float doorOpenAngle = 0.0f;
float windowOpenAngle = 0.0f;
bool doorOpening = false;
bool windowOpening = false;
float doorSpeed = 1.0f;
float windowSpeed = 1.0f;

// Equipment animation variables
bool treadmillActive = false;
float treadmillAnimationTime = 0.0f;
bool exerciseBikeActive = false;
float bikeAnimationTime = 0.0f;
bool benchPressActive = false;
float benchPressAnimationTime = 0.0f;

// Bird's Eye View
bool birdsEyeView = false;

// Rotation around point
bool rotatingAroundPoint = false;
float orbitAngle = 0.0f;
float orbitRadius = 15.0f;
glm::vec3 lookAtPoint = glm::vec3(0.0f, 2.0f, 0.0f);

// Cube vertices and normals for drawing
float cubeVertices[] = {
    // positions          // normals
    -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
     0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
     0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
     0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
    -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
    -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,

    -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
     0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
     0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
     0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
    -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
    -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,

    -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
    -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
    -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
    -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
    -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
    -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,

     0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
     0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
     0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
     0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
     0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
     0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,

    -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
     0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
     0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
     0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
    -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,

    -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
     0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
     0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
     0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
    -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
    -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f
};

unsigned int cubeVAO, cubeVBO;

void setupCube() {
    glGenVertexArrays(1, &cubeVAO);
    glGenBuffers(1, &cubeVBO);
    
    glBindVertexArray(cubeVAO);
    glBindBuffer(GL_ARRAY_BUFFER, cubeVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cubeVertices), cubeVertices, GL_STATIC_DRAW);
    
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    
    glBindVertexArray(0);
}

void drawCube(Shader& shader, glm::mat4 model, glm::vec3 color) {
    shader.use();
    shader.setMat4("model", model);
    shader.setVec3("objectColor", color);
    shader.setVec3("lightPos", glm::vec3(10.0f, 8.0f, 10.0f));
    shader.setVec3("viewPos", camera.Position);
    shader.setVec3("lightColor", glm::vec3(1.0f, 1.0f, 1.0f));
    shader.setBool("lightOn", lightOn);
    
    glBindVertexArray(cubeVAO);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glBindVertexArray(0);
}

void drawRectangle(Shader& shader, glm::mat4 model, glm::vec3 color, float width, float height, float depth) {
    glm::mat4 scaledModel = glm::scale(model, glm::vec3(width, height, depth));
    drawCube(shader, scaledModel, color);
}

void drawCylinder(Shader& shader, glm::mat4 model, glm::vec3 color, float radius, float height) {
    // Simplified cylinder using scaled cube
    glm::mat4 scaledModel = glm::scale(model, glm::vec3(radius, height, radius));
    drawCube(shader, scaledModel, color);
}

void drawSphere(Shader& shader, glm::mat4 model, glm::vec3 color, float radius) {
    // Simplified sphere using scaled cube
    glm::mat4 scaledModel = glm::scale(model, glm::vec3(radius, radius, radius));
    drawCube(shader, scaledModel, color);
}

void drawRoom(Shader& shader) {
    // Gym floor - larger room
    glm::mat4 floorModel = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, 0.0f));
    drawRectangle(shader, floorModel, glm::vec3(0.3f, 0.3f, 0.3f), 30.0f, 0.1f, 20.0f);
    
    // Ceiling
    glm::mat4 ceilingModel = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 8.0f, 0.0f));
    drawRectangle(shader, ceilingModel, glm::vec3(0.8f, 0.8f, 0.9f), 30.0f, 0.1f, 20.0f);
    
    // Back wall
    glm::mat4 backWallModel = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 4.0f, -10.0f));
    drawRectangle(shader, backWallModel, glm::vec3(0.6f, 0.7f, 0.8f), 30.0f, 8.0f, 0.1f);
    
    // Front wall (with door opening)
    glm::mat4 frontWallLeftModel = glm::translate(glm::mat4(1.0f), glm::vec3(-10.0f, 4.0f, 10.0f));
    drawRectangle(shader, frontWallLeftModel, glm::vec3(0.6f, 0.7f, 0.8f), 10.0f, 8.0f, 0.1f);
    
    glm::mat4 frontWallRightModel = glm::translate(glm::mat4(1.0f), glm::vec3(10.0f, 4.0f, 10.0f));
    drawRectangle(shader, frontWallRightModel, glm::vec3(0.6f, 0.7f, 0.8f), 10.0f, 8.0f, 0.1f);
    
    // Left wall
    glm::mat4 leftWallModel = glm::translate(glm::mat4(1.0f), glm::vec3(-15.0f, 4.0f, 0.0f));
    drawRectangle(shader, leftWallModel, glm::vec3(0.7f, 0.8f, 0.7f), 0.1f, 8.0f, 20.0f);
    
    // Right wall (with window)
    glm::mat4 rightWallModel = glm::translate(glm::mat4(1.0f), glm::vec3(15.0f, 4.0f, 0.0f));
    drawRectangle(shader, rightWallModel, glm::vec3(0.7f, 0.8f, 0.7f), 0.1f, 8.0f, 20.0f);
}

void drawFan(Shader& shader) {
    // Update fan rotation
    if (fanRotating) {
        fanRotationAngle += fanRotationSpeed;
        if (fanRotationAngle > 360.0f) fanRotationAngle -= 360.0f;
    }
    
    // Fan base
    glm::mat4 baseModel = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 7.8f, 0.0f));
    drawCylinder(shader, baseModel, glm::vec3(0.2f, 0.2f, 0.2f), 0.5f, 0.2f);
    
    // Fan blades
    glm::mat4 blade1Model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 7.8f, 0.0f));
    blade1Model = glm::rotate(blade1Model, glm::radians(fanRotationAngle), glm::vec3(0.0f, 1.0f, 0.0f));
    blade1Model = glm::translate(blade1Model, glm::vec3(1.5f, 0.0f, 0.0f));
    drawRectangle(shader, blade1Model, glm::vec3(0.8f, 0.2f, 0.2f), 2.0f, 0.05f, 0.4f);
    
    glm::mat4 blade2Model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 7.8f, 0.0f));
    blade2Model = glm::rotate(blade2Model, glm::radians(fanRotationAngle + 120.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    blade2Model = glm::translate(blade2Model, glm::vec3(1.5f, 0.0f, 0.0f));
    drawRectangle(shader, blade2Model, glm::vec3(0.8f, 0.2f, 0.2f), 2.0f, 0.05f, 0.4f);
    
    glm::mat4 blade3Model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 7.8f, 0.0f));
    blade3Model = glm::rotate(blade3Model, glm::radians(fanRotationAngle + 240.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    blade3Model = glm::translate(blade3Model, glm::vec3(1.5f, 0.0f, 0.0f));
    drawRectangle(shader, blade3Model, glm::vec3(0.8f, 0.2f, 0.2f), 2.0f, 0.05f, 0.4f);
}

void drawDoor(Shader& shader) {
    // Update door angle
    if (doorOpening) {
        doorOpenAngle += doorSpeed;
        if (doorOpenAngle > 90.0f) doorOpenAngle = 90.0f;
    } else {
        doorOpenAngle -= doorSpeed;
        if (doorOpenAngle < 0.0f) doorOpenAngle = 0.0f;
    }
    
    // Left door
    glm::mat4 leftDoorModel = glm::translate(glm::mat4(1.0f), glm::vec3(-2.0f, 2.0f, 9.95f));
    leftDoorModel = glm::rotate(leftDoorModel, glm::radians(doorOpenAngle), glm::vec3(0.0f, 1.0f, 0.0f));
    leftDoorModel = glm::translate(leftDoorModel, glm::vec3(2.0f, 0.0f, 0.0f));
    drawRectangle(shader, leftDoorModel, glm::vec3(0.5f, 0.3f, 0.1f), 2.0f, 4.0f, 0.05f);
    
    // Right door
    glm::mat4 rightDoorModel = glm::translate(glm::mat4(1.0f), glm::vec3(2.0f, 2.0f, 9.95f));
    rightDoorModel = glm::rotate(rightDoorModel, glm::radians(-doorOpenAngle), glm::vec3(0.0f, 1.0f, 0.0f));
    rightDoorModel = glm::translate(rightDoorModel, glm::vec3(-2.0f, 0.0f, 0.0f));
    drawRectangle(shader, rightDoorModel, glm::vec3(0.5f, 0.3f, 0.1f), 2.0f, 4.0f, 0.05f);
}

void drawWindow(Shader& shader) {
    // Update window angle
    if (windowOpening) {
        windowOpenAngle += windowSpeed;
        if (windowOpenAngle > 45.0f) windowOpenAngle = 45.0f;
    } else {
        windowOpenAngle -= windowSpeed;
        if (windowOpenAngle < 0.0f) windowOpenAngle = 0.0f;
    }
    
    // Window frame
    glm::mat4 frameModel = glm::translate(glm::mat4(1.0f), glm::vec3(14.95f, 4.0f, 0.0f));
    drawRectangle(shader, frameModel, glm::vec3(0.3f, 0.3f, 0.3f), 0.05f, 4.0f, 6.0f);
    
    // Window glass (opens outward)
    glm::mat4 glassModel = glm::translate(glm::mat4(1.0f), glm::vec3(14.9f, 4.0f, 0.0f));
    glassModel = glm::rotate(glassModel, glm::radians(windowOpenAngle), glm::vec3(0.0f, 1.0f, 0.0f));
    drawRectangle(shader, glassModel, glm::vec3(0.7f, 0.9f, 1.0f), 0.01f, 3.5f, 5.5f);
}

void drawTreadmill(Shader& shader, glm::mat4 model, bool isActive) {
    // Treadmill base
    glm::mat4 baseModel = glm::translate(model, glm::vec3(0.0f, 0.5f, 0.0f));
    drawRectangle(shader, baseModel, glm::vec3(0.3f, 0.3f, 0.3f), 2.0f, 0.1f, 1.0f);
    
    // Console
    glm::mat4 consoleModel = glm::translate(model, glm::vec3(0.8f, 1.2f, 0.0f));
    drawRectangle(shader, consoleModel, glm::vec3(0.1f, 0.1f, 0.1f), 0.4f, 0.3f, 0.01f);
    
    // Running belt
    if (isActive) {
        treadmillAnimationTime += deltaTime * 5.0f;
    }
    
    // Running belt (moving part)
    glm::mat4 beltModel = glm::translate(model, glm::vec3(0.0f, 0.65f, 0.0f));
    float beltOffset = fmod(treadmillAnimationTime, 2.0f);
    beltModel = glm::translate(beltModel, glm::vec3(beltOffset - 1.0f, 0.0f, 0.0f));
    drawRectangle(shader, beltModel, glm::vec3(0.8f, 0.8f, 0.8f), 2.0f, 0.05f, 0.8f);
    
    // Handrails
    glm::mat4 leftRailModel = glm::translate(model, glm::vec3(-0.8f, 0.8f, 0.4f));
    drawCylinder(shader, leftRailModel, glm::vec3(0.8f, 0.8f, 0.8f), 0.05f, 1.0f);
    
    glm::mat4 rightRailModel = glm::translate(model, glm::vec3(-0.8f, 0.8f, -0.4f));
    drawCylinder(shader, rightRailModel, glm::vec3(0.8f, 0.8f, 0.8f), 0.05f, 1.0f);
}

void drawExerciseBike(Shader& shader, glm::mat4 model, bool isActive) {
    // Bike base
    glm::mat4 baseModel = glm::translate(model, glm::vec3(0.0f, 0.3f, 0.0f));
    drawRectangle(shader, baseModel, glm::vec3(0.2f, 0.2f, 0.2f), 1.5f, 0.1f, 0.8f);
    
    // Seat
    glm::mat4 seatModel = glm::translate(model, glm::vec3(0.0f, 0.8f, -0.3f));
    drawRectangle(shader, seatModel, glm::vec3(0.5f, 0.3f, 0.1f), 0.4f, 0.05f, 0.3f);
    
    // Seat post
    glm::mat4 seatPostModel = glm::translate(model, glm::vec3(0.0f, 0.5f, -0.3f));
    drawCylinder(shader, seatPostModel, glm::vec3(0.3f, 0.3f, 0.3f), 0.05f, 0.6f);
    
    // Handle bars
    glm::mat4 handleBaseModel = glm::translate(model, glm::vec3(0.0f, 1.0f, 0.3f));
    drawCylinder(shader, handleBaseModel, glm::vec3(0.3f, 0.3f, 0.3f), 0.05f, 0.4f);
    
    glm::mat4 handleBarModel = glm::translate(model, glm::vec3(0.0f, 1.2f, 0.3f));
    drawRectangle(shader, handleBarModel, glm::vec3(0.3f, 0.3f, 0.3f), 0.8f, 0.05f, 0.05f);
    
    // Pedals and wheel
    if (isActive) {
        bikeAnimationTime += deltaTime * 10.0f;
    }
    
    // Wheel
    glm::mat4 wheelModel = glm::translate(model, glm::vec3(0.0f, 0.5f, 0.0f));
    wheelModel = glm::rotate(wheelModel, glm::radians(bikeAnimationTime), glm::vec3(0.0f, 0.0f, 1.0f));
    drawCylinder(shader, wheelModel, glm::vec3(0.8f, 0.2f, 0.2f), 0.4f, 0.05f);
    
    // Pedals
    glm::mat4 pedal1Model = glm::translate(model, glm::vec3(0.0f, 0.5f, 0.0f));
    pedal1Model = glm::rotate(pedal1Model, glm::radians(bikeAnimationTime), glm::vec3(0.0f, 0.0f, 1.0f));
    pedal1Model = glm::translate(pedal1Model, glm::vec3(0.5f, 0.0f, 0.0f));
    drawRectangle(shader, pedal1Model, glm::vec3(0.1f, 0.1f, 0.1f), 0.3f, 0.02f, 0.1f);
    
    glm::mat4 pedal2Model = glm::translate(model, glm::vec3(0.0f, 0.5f, 0.0f));
    pedal2Model = glm::rotate(pedal2Model, glm::radians(bikeAnimationTime + 180.0f), glm::vec3(0.0f, 0.0f, 1.0f));
    pedal2Model = glm::translate(pedal2Model, glm::vec3(0.5f, 0.0f, 0.0f));
    drawRectangle(shader, pedal2Model, glm::vec3(0.1f, 0.1f, 0.1f), 0.3f, 0.02f, 0.1f);
}

void drawBenchPress(Shader& shader, glm::mat4 model, bool isActive) {
    // Bench
    glm::mat4 benchModel = glm::translate(model, glm::vec3(0.0f, 0.2f, 0.0f));
    drawRectangle(shader, benchModel, glm::vec3(0.7f, 0.7f, 0.7f), 2.0f, 0.1f, 0.5f);
    
    // Bench legs
    glm::mat4 leg1Model = glm::translate(model, glm::vec3(-0.8f, 0.1f, 0.2f));
    drawCylinder(shader, leg1Model, glm::vec3(0.3f, 0.3f, 0.3f), 0.05f, 0.2f);
    
    glm::mat4 leg2Model = glm::translate(model, glm::vec3(0.8f, 0.1f, 0.2f));
    drawCylinder(shader, leg2Model, glm::vec3(0.3f, 0.3f, 0.3f), 0.05f, 0.2f);
    
    glm::mat4 leg3Model = glm::translate(model, glm::vec3(-0.8f, 0.1f, -0.2f));
    drawCylinder(shader, leg3Model, glm::vec3(0.3f, 0.3f, 0.3f), 0.05f, 0.2f);
    
    glm::mat4 leg4Model = glm::translate(model, glm::vec3(0.8f, 0.1f, -0.2f));
    drawCylinder(shader, leg4Model, glm::vec3(0.3f, 0.3f, 0.3f), 0.05f, 0.2f);
    
    // Barbell rack
    glm::mat4 rackLeftModel = glm::translate(model, glm::vec3(-0.6f, 0.6f, 0.0f));
    drawCylinder(shader, rackLeftModel, glm::vec3(0.3f, 0.3f, 0.3f), 0.08f, 1.0f);
    
    glm::mat4 rackRightModel = glm::translate(model, glm::vec3(0.6f, 0.6f, 0.0f));
    drawCylinder(shader, rackRightModel, glm::vec3(0.3f, 0.3f, 0.3f), 0.08f, 1.0f);
    
    // Barbell
    glm::mat4 barbellModel = glm::translate(model, glm::vec3(0.0f, 1.2f, 0.0f));
    if (isActive) {
        benchPressAnimationTime += deltaTime;
        float liftHeight = sin(benchPressAnimationTime * 2.0f) * 0.3f;
        barbellModel = glm::translate(model, glm::vec3(0.0f, 1.2f + liftHeight, 0.0f));
    }
    drawRectangle(shader, barbellModel, glm::vec3(0.8f, 0.8f, 0.8f), 1.4f, 0.05f, 0.05f);
    
    // Weight plates
    glm::mat4 leftWeightModel = glm::translate(model, glm::vec3(-0.7f, 1.2f, 0.0f));
    if (isActive) {
        float liftHeight = sin(benchPressAnimationTime * 2.0f) * 0.3f;
        leftWeightModel = glm::translate(model, glm::vec3(-0.7f, 1.2f + liftHeight, 0.0f));
    }
    drawCylinder(shader, leftWeightModel, glm::vec3(0.8f, 0.2f, 0.2f), 0.2f, 0.1f);
    
    glm::mat4 rightWeightModel = glm::translate(model, glm::vec3(0.7f, 1.2f, 0.0f));
    if (isActive) {
        float liftHeight = sin(benchPressAnimationTime * 2.0f) * 0.3f;
        rightWeightModel = glm::translate(model, glm::vec3(0.7f, 1.2f + liftHeight, 0.0f));
    }
    drawCylinder(shader, rightWeightModel, glm::vec3(0.8f, 0.2f, 0.2f), 0.2f, 0.1f);
}

void drawDumbbellRack(Shader& shader, glm::mat4 model) {
    // Rack base
    glm::mat4 baseModel = glm::translate(model, glm::vec3(0.0f, 0.5f, 0.0f));
    drawRectangle(shader, baseModel, glm::vec3(0.3f, 0.3f, 0.3f), 1.0f, 0.1f, 0.6f);
    
    // Rack posts
    for (int i = -1; i <= 1; i += 2) {
        glm::mat4 postModel = glm::translate(model, glm::vec3(i * 0.4f, 1.0f, 0.0f));
        drawCylinder(shader, postModel, glm::vec3(0.3f, 0.3f, 0.3f), 0.05f, 1.0f);
    }
    
    // Dumbbells
    float weights[] = {0.15f, 0.2f, 0.25f};
    glm::vec3 colors[] = {
        glm::vec3(0.2f, 0.8f, 0.2f),
        glm::vec3(0.8f, 0.8f, 0.2f),
        glm::vec3(0.8f, 0.2f, 0.2f)
    };
    
    for (int i = 0; i < 3; i++) {
        // Left side dumbbell
        glm::mat4 dbHandleModel = glm::translate(model, glm::vec3(-0.4f, 0.3f + i * 0.3f, 0.0f));
        drawCylinder(shader, dbHandleModel, glm::vec3(0.8f, 0.8f, 0.8f), 0.05f, 0.4f);
        
        glm::mat4 dbWeight1Model = glm::translate(model, glm::vec3(-0.4f, 0.3f + i * 0.3f, 0.2f));
        drawCylinder(shader, dbWeight1Model, colors[i], weights[i], 0.1f);
        
        glm::mat4 dbWeight2Model = glm::translate(model, glm::vec3(-0.4f, 0.3f + i * 0.3f, -0.2f));
        drawCylinder(shader, dbWeight2Model, colors[i], weights[i], 0.1f);
        
        // Right side dumbbell
        glm::mat4 dbHandleModel2 = glm::translate(model, glm::vec3(0.4f, 0.3f + i * 0.3f, 0.0f));
        drawCylinder(shader, dbHandleModel2, glm::vec3(0.8f, 0.8f, 0.8f), 0.05f, 0.4f);
        
        glm::mat4 dbWeight3Model = glm::translate(model, glm::vec3(0.4f, 0.3f + i * 0.3f, 0.2f));
        drawCylinder(shader, dbWeight3Model, colors[i], weights[i], 0.1f);
        
        glm::mat4 dbWeight4Model = glm::translate(model, glm::vec3(0.4f, 0.3f + i * 0.3f, -0.2f));
        drawCylinder(shader, dbWeight4Model, colors[i], weights[i], 0.1f);
    }
}

void drawWeightPlates(Shader& shader, glm::mat4 model) {
    // Weight plate tree base
    glm::mat4 baseModel = glm::translate(model, glm::vec3(0.0f, 0.1f, 0.0f));
    drawCylinder(shader, baseModel, glm::vec3(0.3f, 0.3f, 0.3f), 0.15f, 0.2f);
    
    // Center post
    glm::mat4 postModel = glm::translate(model, glm::vec3(0.0f, 0.6f, 0.0f));
    drawCylinder(shader, postModel, glm::vec3(0.3f, 0.3f, 0.3f), 0.03f, 1.0f);
    
    // Weight plates of different sizes
    float radii[] = {0.4f, 0.35f, 0.3f, 0.25f, 0.2f};
    glm::vec3 colors[] = {
        glm::vec3(0.8f, 0.2f, 0.2f),  // Red - 45lb
        glm::vec3(0.8f, 0.4f, 0.2f),  // Orange - 35lb
        glm::vec3(0.8f, 0.8f, 0.2f),  // Yellow - 25lb
        glm::vec3(0.2f, 0.8f, 0.2f),  // Green - 15lb
        glm::vec3(0.2f, 0.2f, 0.8f)   // Blue - 10lb
    };
    
    for (int i = 0; i < 5; i++) {
        glm::mat4 weightModel = glm::translate(model, glm::vec3(0.0f, 0.15f + i * 0.1f, 0.0f));
        drawCylinder(shader, weightModel, colors[i], radii[i], 0.08f);
    }
}

void drawPullUpBar(Shader& shader, glm::mat4 model) {
    // Support posts
    glm::mat4 leftPostModel = glm::translate(model, glm::vec3(-1.0f, 2.0f, 0.0f));
    drawCylinder(shader, leftPostModel, glm::vec3(0.3f, 0.3f, 0.3f), 0.08f, 4.0f);
    
    glm::mat4 rightPostModel = glm::translate(model, glm::vec3(1.0f, 2.0f, 0.0f));
    drawCylinder(shader, rightPostModel, glm::vec3(0.3f, 0.3f, 0.3f), 0.08f, 4.0f);
    
    // Cross bar
    glm::mat4 crossBarModel = glm::translate(model, glm::vec3(0.0f, 4.0f, 0.0f));
    drawCylinder(shader, crossBarModel, glm::vec3(0.8f, 0.8f, 0.8f), 0.05f, 2.2f);
    
    // Top connection
    glm::mat4 topBarModel = glm::translate(model, glm::vec3(0.0f, 4.5f, 0.0f));
    drawRectangle(shader, topBarModel, glm::vec3(0.3f, 0.3f, 0.3f), 2.2f, 0.05f, 0.05f);
}

void drawLightSource(Shader& shader) {
    glm::mat4 lightModel = glm::translate(glm::mat4(1.0f), glm::vec3(10.0f, 8.0f, 10.0f));
    glm::vec3 lightColor = lightOn ? glm::vec3(1.0f, 1.0f, 0.8f) : glm::vec3(0.3f, 0.3f, 0.2f);
    drawSphere(shader, lightModel, lightColor, 0.3f);
}

int main() {
    // GLFW initialization
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

\
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Gymnasium Equipment Demo", NULL, NULL);
    if (window == NULL) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    glEnable(GL_DEPTH_TEST);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    // Create shader
    Shader shader("shader.vs", "shader.fs");
    
    // Setup cube rendering
    setupCube();

    // Main render loop
    while (!glfwWindowShouldClose(window)) {
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput(window);

        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shader.use();

        // Set up projection and view matrices
        glm::mat4 projection;
        glm::mat4 view;
        
        if (birdsEyeView) {
            // Bird's Eye View (top-down orthographic)
            projection = glm::ortho(-20.0f, 20.0f, -20.0f, 20.0f, 0.1f, 100.0f);
            view = glm::lookAt(
                glm::vec3(0.0f, 30.0f, 0.0f),  // Camera position (above)
                glm::vec3(0.0f, 0.0f, 0.0f),   // Look at origin
                glm::vec3(0.0f, 0.0f, -1.0f)   // Up vector
            );
        } else if (rotatingAroundPoint) {
            // Rotate around look-at point
            orbitAngle += 0.5f * deltaTime;
            float camX = sin(orbitAngle) * orbitRadius;
            float camZ = cos(orbitAngle) * orbitRadius;
            camera.Position = glm::vec3(camX, 5.0f, camZ);
            view = glm::lookAt(camera.Position, lookAtPoint, glm::vec3(0.0f, 1.0f, 0.0f));
            projection = glm::perspective(glm::radians(camera.Zoom), 
                                        (float)SCR_WIDTH/(float)SCR_HEIGHT, 
                                        0.1f, 100.0f);
        } else {
            // Normal perspective view
            projection = glm::perspective(glm::radians(camera.Zoom), 
                                        (float)SCR_WIDTH/(float)SCR_HEIGHT, 
                                        0.1f, 100.0f);
            view = camera.GetViewMatrix();
        }
        
        shader.setMat4("projection", projection);
        shader.setMat4("view", view);

        // Draw scene
        drawRoom(shader);
        drawFan(shader);
        drawDoor(shader);
        drawWindow(shader);
        drawLightSource(shader);
        
        // Draw Gym Equipment
        // Treadmill 1
        glm::mat4 treadmill1Model = glm::translate(glm::mat4(1.0f), glm::vec3(-10.0f, 0.0f, -8.0f));
        drawTreadmill(shader, treadmill1Model, treadmillActive);
        
        // Treadmill 2
        glm::mat4 treadmill2Model = glm::translate(glm::mat4(1.0f), glm::vec3(-6.0f, 0.0f, -8.0f));
        drawTreadmill(shader, treadmill2Model, treadmillActive);
        
        // Exercise Bike 1
        glm::mat4 bike1Model = glm::translate(glm::mat4(1.0f), glm::vec3(-2.0f, 0.0f, -8.0f));
        drawExerciseBike(shader, bike1Model, exerciseBikeActive);
        
        // Exercise Bike 2
        glm::mat4 bike2Model = glm::translate(glm::mat4(1.0f), glm::vec3(2.0f, 0.0f, -8.0f));
        drawExerciseBike(shader, bike2Model, exerciseBikeActive);
        
        // Bench Press
        glm::mat4 benchModel = glm::translate(glm::mat4(1.0f), glm::vec3(-8.0f, 0.0f, 0.0f));
        drawBenchPress(shader, benchModel, benchPressActive);
        
        // Dumbbell Rack
        glm::mat4 dumbbellRackModel = glm::translate(glm::mat4(1.0f), glm::vec3(-4.0f, 0.0f, 6.0f));
        drawDumbbellRack(shader, dumbbellRackModel);
        
        // Weight Plates
        glm::mat4 weightModel = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, 6.0f));
        drawWeightPlates(shader, weightModel);
        
        // Pull Up Bar
        glm::mat4 pullUpModel = glm::translate(glm::mat4(1.0f), glm::vec3(8.0f, 0.0f, 0.0f));
        drawPullUpBar(shader, pullUpModel);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &cubeVAO);
    glDeleteBuffers(1, &cubeVBO);
    
    glfwTerminate();
    return 0;
}

void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    // Camera movement
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera.ProcessKeyboard(Camera::FORWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera.ProcessKeyboard(Camera::BACKWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera.ProcessKeyboard(Camera::LEFT, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera.ProcessKeyboard(Camera::RIGHT, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
        camera.ProcessKeyboard(Camera::UP, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS)
        camera.ProcessKeyboard(Camera::DOWN, deltaTime);

    // Pitch, Yaw, Roll rotations (X, Y, Z keys)
    static bool xPressed = false, yPressed = false, zPressed = false;
    
    if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS && !xPressed) {
        camera.ProcessKeyboard(Camera::PITCH_UP, deltaTime);
        xPressed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_X) == GLFW_RELEASE) xPressed = false;
    
    if (glfwGetKey(window, GLFW_KEY_Y) == GLFW_PRESS && !yPressed) {
        camera.ProcessKeyboard(Camera::YAW_RIGHT, deltaTime);
        yPressed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_Y) == GLFW_RELEASE) yPressed = false;
    
    if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS && !zPressed) {
        camera.ProcessKeyboard(Camera::ROLL_RIGHT, deltaTime);
        zPressed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_RELEASE) zPressed = false;

    // Bird's Eye View toggle (B key)
    static bool bPressed = false;
    if (glfwGetKey(window, GLFW_KEY_B) == GLFW_PRESS && !bPressed) {
        birdsEyeView = !birdsEyeView;
        std::cout << "Bird's Eye View: " << (birdsEyeView ? "ON" : "OFF") << std::endl;
        bPressed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_B) == GLFW_RELEASE) bPressed = false;

    // Fan rotation toggle (G key)
    static bool gPressed = false;
    if (glfwGetKey(window, GLFW_KEY_G) == GLFW_PRESS && !gPressed) {
        fanRotating = !fanRotating;
        std::cout << "Fan rotation: " << (fanRotating ? "ON" : "OFF") << std::endl;
        gPressed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_G) == GLFW_RELEASE) gPressed = false;

    // Light toggle (L key)
    static bool lPressed = false;
    if (glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS && !lPressed) {
        lightOn = !lightOn;
        std::cout << "Light: " << (lightOn ? "ON" : "OFF") << std::endl;
        lPressed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_L) == GLFW_RELEASE) lPressed = false;

    // Door open/close toggle (O key)
    static bool oPressed = false;
    if (glfwGetKey(window, GLFW_KEY_O) == GLFW_PRESS && !oPressed) {
        doorOpening = !doorOpening;
        std::cout << "Door: " << (doorOpening ? "OPENING" : "CLOSING") << std::endl;
        oPressed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_O) == GLFW_RELEASE) oPressed = false;

    // Window open/close toggle (P key)
    static bool pPressed = false;
    if (glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS && !pPressed) {
        windowOpening = !windowOpening;
        std::cout << "Window: " << (windowOpening ? "OPENING" : "CLOSING") << std::endl;
        pPressed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_P) == GLFW_RELEASE) pPressed = false;

    // Treadmill toggle (1 key)
    static bool onePressed = false;
    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS && !onePressed) {
        treadmillActive = !treadmillActive;
        std::cout << "Treadmill: " << (treadmillActive ? "ACTIVE" : "INACTIVE") << std::endl;
        onePressed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_RELEASE) onePressed = false;

    // Exercise Bike toggle (2 key)
    static bool twoPressed = false;
    if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS && !twoPressed) {
        exerciseBikeActive = !exerciseBikeActive;
        std::cout << "Exercise Bike: " << (exerciseBikeActive ? "ACTIVE" : "INACTIVE") << std::endl;
        twoPressed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_2) == GLFW_RELEASE) twoPressed = false;

    // Bench Press toggle (3 key)
    static bool threePressed = false;
    if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS && !threePressed) {
        benchPressActive = !benchPressActive;
        std::cout << "Bench Press: " << (benchPressActive ? "ACTIVE" : "INACTIVE") << std::endl;
        threePressed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_3) == GLFW_RELEASE) threePressed = false;

    // Rotate around look-at point (F key)
    static bool fPressed = false;
    if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS && !fPressed) {
        rotatingAroundPoint = !rotatingAroundPoint;
        if (rotatingAroundPoint) {
            // Store current look-at point
            lookAtPoint = camera.Position + camera.Front;
            orbitRadius = glm::length(camera.Position - lookAtPoint);
        }
        std::cout << "Rotate around point: " << (rotatingAroundPoint ? "ON" : "OFF") << std::endl;
        fPressed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_F) == GLFW_RELEASE) fPressed = false;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

void mouse_callback(GLFWwindow* window, double xposIn, double yposIn) {
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (firstMouse) {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;

    lastX = xpos;
    lastY = ypos;

    camera.ProcessMouseMovement(xoffset, yoffset);
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
    camera.ProcessMouseScroll(static_cast<float>(yoffset));
}