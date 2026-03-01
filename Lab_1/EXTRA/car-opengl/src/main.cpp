#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <filesystem>

// Function declarations
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);
unsigned int loadShaders(const char* vertexPath, const char* fragmentPath);
std::string readShaderFile(const char* filePath);
std::string getShaderPath();

// Settings
const unsigned int SCR_WIDTH = 920;
const unsigned int SCR_HEIGHT = 390;

// Transformation variables
float carRotateAngle = 0.0f;
float carTranslate_X = 0.0f;
float carTranslate_Y = 0.0f;
float carScale_X = 1.0f;
float carScale_Y = 1.0f;

// Wheel rotation for animation
float wheelRotationAngle = 0.0f;
float wheelRotationSpeed = 2.0f;
bool animateWheels = false;

// Individual part transformations
float wheel1Rotate = 0.0f;
float wheel2Rotate = 0.0f;
float doorOpenAngle = 0.0f;
float windowOpenAngle = 0.0f;

// Selected part for individual transformation
enum CarPart {
    CAR_BODY,
    FRONT_WHEEL,
    BACK_WHEEL,
    DOOR,
    WINDOW,
    WHOLE_CAR
};
CarPart selectedPart = WHOLE_CAR;

// Function to get the correct shader path
std::string getShaderPath() {
    // Try multiple possible paths based on where the executable is running from
    std::vector<std::string> possiblePaths = {
        "shaders/",                 // If running from project root
        "../shaders/",              // If running from app/ directory
        "../../shaders/",           // If running from build/ directory
        "./"                        // Current directory
    };
    
    for (const auto& path : possiblePaths) {
        std::ifstream testFile(path + "vertex_shader.glsl");
        if (testFile.good()) {
            testFile.close();
            std::cout << "Found shaders at: " << path << std::endl;
            return path;
        }
        testFile.close();
    }
    
    // If no shaders found, try to find them
    std::cout << "Warning: Could not find shaders directory automatically." << std::endl;
    std::cout << "Please make sure shader files are in 'shaders/' directory relative to the executable." << std::endl;
    return "shaders/";  // Default
}

// Function to read shader files
std::string readShaderFile(const char* filePath) {
    std::string content;
    std::ifstream fileStream(filePath, std::ios::in);
    if (!fileStream.is_open()) {
        std::cerr << "Could not read file " << filePath << ". File does not exist." << std::endl;
        return "";
    }
    std::string line = "";
    while (!fileStream.eof()) {
        std::getline(fileStream, line);
        content.append(line + "\n");
    }
    fileStream.close();
    return content;
}

// Function to load shaders from files
unsigned int loadShaders(const char* vertexPath, const char* fragmentPath) {
    // Read shader files
    std::string vertexCode = readShaderFile(vertexPath);
    std::string fragmentCode = readShaderFile(fragmentPath);
    
    if (vertexCode.empty() || fragmentCode.empty()) {
        std::cerr << "Failed to read shader files: " << vertexPath << " or " << fragmentPath << std::endl;
        return 0;
    }
    
    const char* vertexShaderSource = vertexCode.c_str();
    const char* fragmentShaderSource = fragmentCode.c_str();
    
    // Compile vertex shader
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);
    
    // Check vertex shader compilation
    int success;
    char infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
        return 0;
    }
    
    // Compile fragment shader
    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);
    
    // Check fragment shader compilation
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
        return 0;
    }
    
    // Link shaders
    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    
    // Check linking errors
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
        return 0;
    }
    
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
    
    return shaderProgram;
}

// Car part drawing functions
void drawCarPart(unsigned int shaderProgram, const std::vector<float>& vertices, 
                 const glm::mat4& carTransform, const glm::mat4& partTransform) {
    // Combine transformations: car transformation * part's individual transformation
    glm::mat4 finalTransform = carTransform * partTransform;
    
    unsigned int VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
    
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    
    glUseProgram(shaderProgram);
    unsigned int transformLoc = glGetUniformLocation(shaderProgram, "transform");
    glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(finalTransform));
    
    glDrawArrays(GL_TRIANGLE_FAN, 0, vertices.size() / 3);
    
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}

// Wrapper functions for each car part (using simplified geometry for demo)
void drawCarBody(unsigned int shaderProgram, const glm::mat4& carTransform, const glm::mat4& bodyTransform) {
    std::vector<float> vertices = {
        // Simplified car body (rectangle)
        0.0f, 0.0f, 0.0f,
        0.8f, 0.0f, 0.0f,
        0.8f, 0.3f, 0.0f,
        0.0f, 0.3f, 0.0f
    };
    drawCarPart(shaderProgram, vertices, carTransform, bodyTransform);
}

void drawCarUpperBody(unsigned int shaderProgram, const glm::mat4& carTransform, const glm::mat4& partTransform) {
    std::vector<float> vertices = {
        // Car upper body (trapezoid)
        0.1f, 0.3f, 0.0f,
        0.7f, 0.3f, 0.0f,
        0.6f, 0.5f, 0.0f,
        0.2f, 0.5f, 0.0f
    };
    drawCarPart(shaderProgram, vertices, carTransform, partTransform);
}

void drawWheel(unsigned int shaderProgram, const glm::mat4& carTransform, 
               const glm::mat4& wheelTransform, bool isFrontWheel) {
    std::vector<float> vertices;
    const int segments = 32;
    const float radius = 0.08f;
    
    // Create a circle for the wheel
    vertices.push_back(0.0f);  // Center point
    vertices.push_back(0.0f);
    vertices.push_back(0.0f);
    
    for (int i = 0; i <= segments; i++) {
        float angle = 2.0f * glm::pi<float>() * float(i) / float(segments);
        vertices.push_back(cos(angle) * radius);
        vertices.push_back(sin(angle) * radius);
        vertices.push_back(0.0f);
    }
    
    drawCarPart(shaderProgram, vertices, carTransform, wheelTransform);
}

void drawDoor(unsigned int shaderProgram, const glm::mat4& carTransform, const glm::mat4& doorTransform) {
    std::vector<float> vertices = {
        // Door rectangle
        0.3f, 0.0f, 0.0f,
        0.5f, 0.0f, 0.0f,
        0.5f, 0.25f, 0.0f,
        0.3f, 0.25f, 0.0f
    };
    drawCarPart(shaderProgram, vertices, carTransform, doorTransform);
}

void drawWindow(unsigned int shaderProgram, const glm::mat4& carTransform, const glm::mat4& windowTransform) {
    std::vector<float> vertices = {
        // Window rectangle
        0.35f, 0.35f, 0.0f,
        0.45f, 0.35f, 0.0f,
        0.45f, 0.45f, 0.0f,
        0.35f, 0.45f, 0.0f
    };
    drawCarPart(shaderProgram, vertices, carTransform, windowTransform);
}

void drawEntireCar(unsigned int shaderPrograms[], const glm::mat4& carTransform) {
    // Apply individual part transformations
    glm::mat4 identity = glm::mat4(1.0f);
    
    // Car body (no individual transformation beyond car transform)
    drawCarBody(shaderPrograms[4], carTransform, identity);
    
    // Car upper body
    drawCarUpperBody(shaderPrograms[6], carTransform, identity);
    
    // Front wheel with individual rotation and position
    glm::mat4 frontWheelTransform = glm::mat4(1.0f);
    frontWheelTransform = glm::translate(frontWheelTransform, glm::vec3(0.15f, -0.08f, 0.0f));
    frontWheelTransform = glm::rotate(frontWheelTransform, glm::radians(wheel1Rotate), glm::vec3(0.0f, 0.0f, 1.0f));
    drawWheel(shaderPrograms[1], carTransform, frontWheelTransform, true);
    
    // Back wheel with individual rotation and position
    glm::mat4 backWheelTransform = glm::mat4(1.0f);
    backWheelTransform = glm::translate(backWheelTransform, glm::vec3(0.65f, -0.08f, 0.0f));
    backWheelTransform = glm::rotate(backWheelTransform, glm::radians(wheel2Rotate), glm::vec3(0.0f, 0.0f, 1.0f));
    drawWheel(shaderPrograms[1], carTransform, backWheelTransform, false);
    
    // Door with opening transformation
    glm::mat4 doorTransform = glm::mat4(1.0f);
    doorTransform = glm::translate(doorTransform, glm::vec3(0.3f, 0.0f, 0.0f));
    doorTransform = glm::rotate(doorTransform, glm::radians(doorOpenAngle), glm::vec3(0.0f, 0.0f, 1.0f));
    doorTransform = glm::translate(doorTransform, glm::vec3(-0.3f, 0.0f, 0.0f));
    drawDoor(shaderPrograms[0], carTransform, doorTransform);
    
    // Window with opening transformation
    glm::mat4 windowTransform = glm::mat4(1.0f);
    windowTransform = glm::translate(windowTransform, glm::vec3(0.4f, 0.4f, 0.0f));
    windowTransform = glm::rotate(windowTransform, glm::radians(windowOpenAngle), glm::vec3(0.0f, 0.0f, 1.0f));
    windowTransform = glm::translate(windowTransform, glm::vec3(-0.4f, -0.4f, 0.0f));
    drawWindow(shaderPrograms[2], carTransform, windowTransform);
}

int main() {
    // Initialize GLFW
    if (!glfwInit()) {
        std::cout << "Failed to initialize GLFW" << std::endl;
        return -1;
    }
    
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif
    
    // Create window
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, 
                                          "CSE 4208: Interactive Car Transformation", NULL, NULL);
    if (window == NULL) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    
    // Initialize GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }
    
    // Get shader path
    std::string shaderPath = getShaderPath();
    std::cout << "Shader path: " << shaderPath << std::endl;
    
    // Load shaders from files
    unsigned int shaderPrograms[7];
    shaderPrograms[0] = loadShaders((shaderPath + "vertex_shader.glsl").c_str(), 
                                    (shaderPath + "fragment_shader1.glsl").c_str());
    shaderPrograms[1] = loadShaders((shaderPath + "vertex_shader.glsl").c_str(), 
                                    (shaderPath + "fragment_shader2.glsl").c_str());
    shaderPrograms[2] = loadShaders((shaderPath + "vertex_shader.glsl").c_str(), 
                                    (shaderPath + "fragment_shader3.glsl").c_str());
    shaderPrograms[3] = loadShaders((shaderPath + "vertex_shader.glsl").c_str(), 
                                    (shaderPath + "fragment_shader4.glsl").c_str());
    shaderPrograms[4] = loadShaders((shaderPath + "vertex_shader.glsl").c_str(), 
                                    (shaderPath + "fragment_shader5.glsl").c_str());
    shaderPrograms[5] = loadShaders((shaderPath + "vertex_shader.glsl").c_str(), 
                                    (shaderPath + "fragment_shader6.glsl").c_str());
    shaderPrograms[6] = loadShaders((shaderPath + "vertex_shader.glsl").c_str(), 
                                    (shaderPath + "fragment_shader7.glsl").c_str());
    
    // Check if all shaders loaded successfully
    bool allShadersLoaded = true;
    for (int i = 0; i < 7; i++) {
        if (shaderPrograms[i] == 0) {
            std::cout << "Failed to load shader program " << i << std::endl;
            allShadersLoaded = false;
        }
    }
    
    if (!allShadersLoaded) {
        std::cout << "Some shaders failed to load. Continuing with available shaders..." << std::endl;
    }
    
    // Enable blending for transparency
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    // Print controls
    std::cout << "\n=== Interactive Car Controls ===" << std::endl;
    std::cout << "1-5: Select part (1=Whole Car, 2=Front Wheel, 3=Back Wheel, 4=Door, 5=Window)" << std::endl;
    std::cout << "WASD: Move selected part" << std::endl;
    std::cout << "Q/E: Rotate selected part" << std::endl;
    std::cout << "Z/X: Scale selected part (whole car only)" << std::endl;
    std::cout << "R: Reset all transformations" << std::endl;
    std::cout << "SPACE: Toggle wheel animation" << std::endl;
    std::cout << "ESC: Exit" << std::endl;
    std::cout << "=============================\n" << std::endl;
    
    // Main render loop
    while (!glfwWindowShouldClose(window)) {
        // Process input
        processInput(window);
        
        // Update wheel rotation if animation is enabled
        if (animateWheels) {
            wheel1Rotate += wheelRotationSpeed;
            wheel2Rotate += wheelRotationSpeed;
        }
        
        // Render
        glClearColor(0.7f, 0.7f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        
        // Calculate car transformation matrix
        glm::mat4 carTransform = glm::mat4(1.0f);
        carTransform = glm::translate(carTransform, glm::vec3(carTranslate_X, carTranslate_Y, 0.0f));
        carTransform = glm::rotate(carTransform, glm::radians(carRotateAngle), glm::vec3(0.0f, 0.0f, 1.0f));
        carTransform = glm::scale(carTransform, glm::vec3(carScale_X, carScale_Y, 1.0f));
        
        // Draw the entire car with individual part transformations
        drawEntireCar(shaderPrograms, carTransform);
        
        // Swap buffers and poll events
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    
    // Cleanup
    for (int i = 0; i < 7; i++) {
        if (shaderPrograms[i] != 0) {
            glDeleteProgram(shaderPrograms[i]);
        }
    }
    
    glfwTerminate();
    return 0;
}

// Input processing function
void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
    
    // Part selection
    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) {
        selectedPart = WHOLE_CAR;
        std::cout << "Selected: Whole Car" << std::endl;
        // Small delay to avoid multiple prints
        glfwWaitEventsTimeout(0.1);
    }
    if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) {
        selectedPart = FRONT_WHEEL;
        std::cout << "Selected: Front Wheel" << std::endl;
        glfwWaitEventsTimeout(0.1);
    }
    if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS) {
        selectedPart = BACK_WHEEL;
        std::cout << "Selected: Back Wheel" << std::endl;
        glfwWaitEventsTimeout(0.1);
    }
    if (glfwGetKey(window, GLFW_KEY_4) == GLFW_PRESS) {
        selectedPart = DOOR;
        std::cout << "Selected: Door" << std::endl;
        glfwWaitEventsTimeout(0.1);
    }
    if (glfwGetKey(window, GLFW_KEY_5) == GLFW_PRESS) {
        selectedPart = WINDOW;
        std::cout << "Selected: Window" << std::endl;
        glfwWaitEventsTimeout(0.1);
    }
    
    // Transformations based on selected part
    float moveSpeed = 0.01f;
    float rotateSpeed = 1.0f;
    float scaleSpeed = 0.01f;
    
    // Movement - only for whole car
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        switch (selectedPart) {
            case WHOLE_CAR: carTranslate_Y += moveSpeed; break;
            default: break;
        }
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        switch (selectedPart) {
            case WHOLE_CAR: carTranslate_Y -= moveSpeed; break;
            default: break;
        }
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        switch (selectedPart) {
            case WHOLE_CAR: carTranslate_X -= moveSpeed; break;
            default: break;
        }
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        switch (selectedPart) {
            case WHOLE_CAR: carTranslate_X += moveSpeed; break;
            default: break;
        }
    }
    
    // Rotation
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) {
        switch (selectedPart) {
            case WHOLE_CAR: carRotateAngle -= rotateSpeed; break;
            case FRONT_WHEEL: wheel1Rotate -= rotateSpeed; break;
            case BACK_WHEEL: wheel2Rotate -= rotateSpeed; break;
            case DOOR: 
                if (doorOpenAngle > -90.0f) doorOpenAngle -= rotateSpeed; 
                break;
            case WINDOW: 
                if (windowOpenAngle < 30.0f) windowOpenAngle += rotateSpeed; 
                break;
            default: break;
        }
    }
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) {
        switch (selectedPart) {
            case WHOLE_CAR: carRotateAngle += rotateSpeed; break;
            case FRONT_WHEEL: wheel1Rotate += rotateSpeed; break;
            case BACK_WHEEL: wheel2Rotate += rotateSpeed; break;
            case DOOR: 
                if (doorOpenAngle < 90.0f) doorOpenAngle += rotateSpeed; 
                break;
            case WINDOW: 
                if (windowOpenAngle > -30.0f) windowOpenAngle -= rotateSpeed; 
                break;
            default: break;
        }
    }
    
    // Scaling - only for whole car
    if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS) {
        switch (selectedPart) {
            case WHOLE_CAR: 
                if (carScale_X > 0.1f && carScale_Y > 0.1f) {
                    carScale_X -= scaleSpeed;
                    carScale_Y -= scaleSpeed;
                }
                break;
            default: break;
        }
    }
    if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS) {
        switch (selectedPart) {
            case WHOLE_CAR: 
                if (carScale_X < 3.0f && carScale_Y < 3.0f) {
                    carScale_X += scaleSpeed;
                    carScale_Y += scaleSpeed;
                }
                break;
            default: break;
        }
    }
    
    // Reset all transformations
    static bool rKeyPressed = false;
    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS && !rKeyPressed) {
        carRotateAngle = 0.0f;
        carTranslate_X = 0.0f;
        carTranslate_Y = 0.0f;
        carScale_X = 1.0f;
        carScale_Y = 1.0f;
        wheel1Rotate = 0.0f;
        wheel2Rotate = 0.0f;
        doorOpenAngle = 0.0f;
        windowOpenAngle = 0.0f;
        animateWheels = false;
        std::cout << "All transformations reset" << std::endl;
        rKeyPressed = true;
        glfwWaitEventsTimeout(0.3);
    }
    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_RELEASE) {
        rKeyPressed = false;
    }
    
    // Toggle wheel animation
    static bool spaceKeyPressed = false;
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS && !spaceKeyPressed) {
        animateWheels = !animateWheels;
        std::cout << "Wheel animation: " << (animateWheels ? "ON" : "OFF") << std::endl;
        spaceKeyPressed = true;
        glfwWaitEventsTimeout(0.3);
    }
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_RELEASE) {
        spaceKeyPressed = false;
    }
}

// Window resize callback
void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}