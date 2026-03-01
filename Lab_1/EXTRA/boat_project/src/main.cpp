//
//  main.cpp
//  Interactive Boat
//
//  Interactive 2D boat with hierarchical transformations
//

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);

// settings
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

// Global transformation variables for entire boat
float boatRotateAngle = 0.0f;
float boatTranslate_X = 0.0f;
float boatTranslate_Y = 0.0f;
float boatScale_X = 1.0f;
float boatScale_Y = 1.0f;

// Transformation variables for individual parts
float wheelRotateAngle = 0.0f;  // For propellers/wheels
float doorTranslate_X = 0.0f;   // For doors
float windowScale = 1.0f;       // For windows

// Helper function to read shader file
string readShaderFile(const char* filePath) {
    string shaderCode;
    ifstream shaderFile;
    shaderFile.exceptions(ifstream::failbit | ifstream::badbit);
    try {
        shaderFile.open(filePath);
        stringstream shaderStream;
        shaderStream << shaderFile.rdbuf();
        shaderFile.close();
        shaderCode = shaderStream.str();
    }
    catch (ifstream::failure& e) {
        cout << "ERROR::SHADER::FILE_NOT_SUCCESSFULLY_READ: " << e.what() << endl;
    }
    return shaderCode;
}

// Helper function to compile shader
unsigned int compileShader(unsigned int type, const string& source) {
    unsigned int shader = glCreateShader(type);
    const char* src = source.c_str();
    glShaderSource(shader, 1, &src, NULL);
    glCompileShader(shader);
    
    int success;
    char infoLog[512];
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(shader, 512, NULL, infoLog);
        string shaderType = (type == GL_VERTEX_SHADER) ? "VERTEX" : "FRAGMENT";
        cout << "ERROR::SHADER::" << shaderType << "::COMPILATION_FAILED\n" << infoLog << endl;
    }
    return shader;
}

// Helper function to create shader program
unsigned int createShaderProgram(const string& vertexPath, const string& fragmentPath) {
    string vertexCode = readShaderFile(vertexPath.c_str());
    string fragmentCode = readShaderFile(fragmentPath.c_str());
    
    unsigned int vertexShader = compileShader(GL_VERTEX_SHADER, vertexCode);
    unsigned int fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentCode);
    
    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    
    int success;
    char infoLog[512];
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << endl;
    }
    
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
    
    return shaderProgram;
}

int main()
{
    // glfw: initialize and configure
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    // glfw window creation
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "CSE 4208: Interactive Boat - Computer Graphics Laboratory", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // glad: load all OpenGL function pointers
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // build and compile our shader program from files
    unsigned int shaderProgram = createShaderProgram("shaders/vertex_shader.glsl", "shaders/fragment_shader.glsl");

    // Accurate motor yacht design matching the image description exactly
    // Boat pointing left (bow on left), starboard side more visible, streamlined with rounded edges
    float vertices[] = {
        // Water surface (light blue) - subtle shadow area
        -1.0f, -0.5f, 0.0f,   // 0
        -1.0f, -0.52f, 0.0f,  // 1
        1.0f, -0.52f, 0.0f,   // 2
        1.0f, -0.5f, 0.0f,    // 3
        
        // Hull - bottom keel (dark blue waterline stripe)
        -0.9f, -0.48f, 0.0f,  // 4 - bow tip
        -0.85f, -0.51f, 0.0f, // 5
        -0.7f, -0.53f, 0.0f,  // 6
        -0.4f, -0.54f, 0.0f,  // 7
        0.4f, -0.54f, 0.0f,   // 8
        0.7f, -0.53f, 0.0f,   // 9
        0.82f, -0.51f, 0.0f,  // 10
        0.85f, -0.48f, 0.0f,  // 11 - stern
        
        // Hull - main body lower (pale lavender) - smooth rounded curves
        -0.9f, -0.48f, 0.0f,  // 12
        -0.87f, -0.42f, 0.0f, // 13
        -0.78f, -0.35f, 0.0f, // 14
        -0.55f, -0.3f, 0.0f,  // 15
        0.55f, -0.3f, 0.0f,   // 16
        0.78f, -0.35f, 0.0f,  // 17
        0.87f, -0.42f, 0.0f,  // 18
        0.85f, -0.48f, 0.0f,  // 19
        
        // Hull - main body upper (pale lavender) - to deck level, rounded
        -0.9f, -0.42f, 0.0f,  // 20
        -0.85f, -0.28f, 0.0f, // 21
        -0.75f, -0.18f, 0.0f, // 22
        -0.55f, -0.12f, 0.0f, // 23
        0.55f, -0.12f, 0.0f,  // 24
        0.75f, -0.18f, 0.0f,  // 25
        0.85f, -0.28f, 0.0f,  // 26
        0.87f, -0.42f, 0.0f,  // 27
        
        // Main deck surface (smooth curved)
        -0.9f, -0.12f, 0.0f,  // 28
        -0.82f, -0.02f, 0.0f, // 29
        -0.65f, 0.01f, 0.0f,  // 30
        -0.45f, 0.02f, 0.0f,  // 31
        0.45f, 0.02f, 0.0f,   // 32
        0.65f, 0.01f, 0.0f,   // 33
        0.82f, -0.02f, 0.0f,  // 34
        0.85f, -0.12f, 0.0f,  // 35
        
        // Main deck cabin base (peach/salmon) - prominent section, rounded
        -0.68f, 0.02f, 0.0f,  // 36
        -0.63f, 0.26f, 0.0f,  // 37
        -0.58f, 0.29f, 0.0f,  // 38
        0.52f, 0.29f, 0.0f,   // 39
        0.57f, 0.26f, 0.0f,   // 40
        0.62f, 0.02f, 0.0f,   // 41
        
        // Main deck cabin upper (peach/salmon) - lower part of upper deck
        -0.63f, 0.29f, 0.0f,  // 42
        -0.58f, 0.43f, 0.0f,  // 43
        -0.53f, 0.46f, 0.0f,  // 44
        0.47f, 0.46f, 0.0f,   // 45
        0.52f, 0.43f, 0.0f,   // 46
        0.57f, 0.29f, 0.0f,   // 47
        
        // Windows on main deck - rectangular, multiple windows
        // Window 1 (left)
        -0.58f, 0.13f, 0.0f,  // 48
        -0.58f, 0.23f, 0.0f,  // 49
        -0.43f, 0.24f, 0.0f,  // 50
        -0.43f, 0.14f, 0.0f,  // 51
        
        // Window 2
        -0.38f, 0.13f, 0.0f,  // 52
        -0.38f, 0.23f, 0.0f,  // 53
        -0.23f, 0.24f, 0.0f,  // 54
        -0.23f, 0.14f, 0.0f,  // 55
        
        // Window 3
        0.23f, 0.13f, 0.0f,   // 56
        0.23f, 0.23f, 0.0f,   // 57
        0.38f, 0.24f, 0.0f,   // 58
        0.38f, 0.14f, 0.0f,   // 59
        
        // Window 4
        0.43f, 0.13f, 0.0f,   // 60
        0.43f, 0.23f, 0.0f,   // 61
        0.58f, 0.24f, 0.0f,   // 62
        0.58f, 0.14f, 0.0f,   // 63
        
        // Portholes (oval-shaped) - two small portholes below main deck windows
        // Porthole 1 (left) - more oval
        -0.52f, -0.2f, 0.0f,  // 64 center
        -0.54f, -0.2f, 0.0f,  // 65
        -0.52f, -0.22f, 0.0f, // 66
        -0.5f, -0.2f, 0.0f,   // 67
        -0.52f, -0.18f, 0.0f, // 68
        
        // Porthole 2 (right) - more oval
        0.52f, -0.2f, 0.0f,   // 69 center
        0.5f, -0.2f, 0.0f,    // 70
        0.52f, -0.22f, 0.0f,  // 71
        0.54f, -0.2f, 0.0f,   // 72
        0.52f, -0.18f, 0.0f,  // 73
        
        // Flybridge lower section (white) - upper part of cabin
        -0.48f, 0.46f, 0.0f,  // 74
        -0.43f, 0.53f, 0.0f,  // 75
        -0.38f, 0.56f, 0.0f,  // 76
        0.33f, 0.56f, 0.0f,   // 77
        0.38f, 0.53f, 0.0f,   // 78
        0.43f, 0.46f, 0.0f,   // 79
        
        // Flybridge upper section (white) - sloped front, flat top
        -0.43f, 0.56f, 0.0f,  // 80
        -0.38f, 0.63f, 0.0f,  // 81
        -0.33f, 0.66f, 0.0f,  // 82
        0.28f, 0.66f, 0.0f,   // 83 - flat top
        0.33f, 0.63f, 0.0f,   // 84
        0.38f, 0.56f, 0.0f,   // 85
        
        // Flybridge peach accent (lower part of upper deck cabin)
        -0.38f, 0.56f, 0.0f,  // 86
        -0.33f, 0.59f, 0.0f,  // 87
        0.28f, 0.59f, 0.0f,   // 88
        0.33f, 0.56f, 0.0f,   // 89
        
        // Flybridge windows (angular, larger) - suggesting helm station
        -0.33f, 0.58f, 0.0f,  // 90
        -0.33f, 0.64f, 0.0f,  // 91
        -0.2f, 0.65f, 0.0f,   // 92
        -0.2f, 0.59f, 0.0f,   // 93
        
        0.2f, 0.58f, 0.0f,    // 94
        0.2f, 0.64f, 0.0f,    // 95
        0.33f, 0.65f, 0.0f,   // 96
        0.33f, 0.59f, 0.0f,   // 97
        
        // Railings (light grey/silver) - thin, curved up at bow
        -0.9f, -0.02f, 0.0f,  // 98 - bow railing (curved up)
        -0.85f, 0.04f, 0.0f,  // 99
        -0.78f, 0.08f, 0.0f,  // 100
        -0.68f, 0.1f, 0.0f,   // 101
        -0.55f, 0.11f, 0.0f,  // 102
        0.55f, 0.11f, 0.0f,   // 103
        0.68f, 0.1f, 0.0f,    // 104
        0.78f, 0.08f, 0.0f,   // 105
        0.85f, 0.04f, 0.0f,   // 106
        0.87f, -0.02f, 0.0f,  // 107
        
        // Bow (sharply pointed, railing curves up)
        -0.9f, -0.48f, 0.0f,  // 108
        -0.94f, -0.28f, 0.0f, // 109
        -0.9f, -0.02f, 0.0f,  // 110
        
        // Propellers (for rotation) - positioned at stern
        // Left propeller
        -0.4f, -0.54f, 0.0f,  // 111 (center)
        -0.45f, -0.54f, 0.0f, // 112
        -0.4f, -0.59f, 0.0f,  // 113
        -0.35f, -0.54f, 0.0f, // 114
        -0.4f, -0.49f, 0.0f,  // 115
        
        // Right propeller
        0.4f, -0.54f, 0.0f,   // 116 (center)
        0.35f, -0.54f, 0.0f,  // 117
        0.4f, -0.59f, 0.0f,   // 118
        0.45f, -0.54f, 0.0f,  // 119
        0.4f, -0.49f, 0.0f,   // 120
        
        // Door (for translation) - on main deck
        -0.05f, 0.02f, 0.0f,  // 121
        -0.05f, 0.21f, 0.0f,  // 122
        0.05f, 0.21f, 0.0f,   // 123
        0.05f, 0.02f, 0.0f,   // 124
        
        // Antenna/Mast (white, small, on flybridge top)
        0.0f, 0.66f, 0.0f,    // 125
        0.01f, 0.66f, 0.0f,   // 126
        0.01f, 0.76f, 0.0f,   // 127
        0.0f, 0.76f, 0.0f,    // 128
    };

    // Define indices for different parts
    struct BoatPart {
        int startIndex;
        int count;
        unsigned int drawMode;
    };
    
    // Parts definition - accurate to image description
    BoatPart parts[] = {
        {0, 4, GL_TRIANGLE_FAN},      // Water surface (light blue)
        {4, 8, GL_TRIANGLE_FAN},      // Hull bottom keel (dark blue waterline stripe)
        {12, 8, GL_TRIANGLE_FAN},     // Hull lower (pale lavender) - smooth rounded
        {20, 8, GL_TRIANGLE_FAN},     // Hull upper (pale lavender) - smooth rounded
        {28, 8, GL_TRIANGLE_FAN},     // Main deck surface (smooth curved)
        {36, 6, GL_TRIANGLE_FAN},     // Main cabin base (peach/salmon) - prominent section
        {42, 6, GL_TRIANGLE_FAN},     // Main cabin upper (peach/salmon) - lower part of upper deck
        {48, 4, GL_TRIANGLE_FAN},     // Window 1 (rectangular)
        {52, 4, GL_TRIANGLE_FAN},     // Window 2 (rectangular)
        {56, 4, GL_TRIANGLE_FAN},     // Window 3 (rectangular)
        {60, 4, GL_TRIANGLE_FAN},     // Window 4 (rectangular)
        {64, 5, GL_TRIANGLE_FAN},     // Porthole 1 (oval-shaped)
        {69, 5, GL_TRIANGLE_FAN},     // Porthole 2 (oval-shaped)
        {74, 6, GL_TRIANGLE_FAN},     // Flybridge lower (white) - upper part of cabin
        {80, 6, GL_TRIANGLE_FAN},     // Flybridge upper (white) - sloped front, flat top
        {86, 4, GL_TRIANGLE_FAN},     // Flybridge peach accent (lower part)
        {90, 4, GL_TRIANGLE_FAN},     // Flybridge window 1 (angular, larger)
        {94, 4, GL_TRIANGLE_FAN},     // Flybridge window 2 (angular, larger)
        {98, 10, GL_LINE_STRIP},      // Railings (light grey/silver, curved up at bow)
        {108, 3, GL_TRIANGLES},       // Bow (sharply pointed)
        {111, 5, GL_TRIANGLE_FAN},    // Left propeller
        {116, 5, GL_TRIANGLE_FAN},    // Right propeller
        {121, 4, GL_TRIANGLE_FAN},    // Door
        {125, 4, GL_TRIANGLE_FAN},    // Antenna (white, small, on flybridge)
    };
    
    int numParts = sizeof(parts) / sizeof(BoatPart);

    unsigned int VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // render loop
    while (!glfwWindowShouldClose(window))
    {
        processInput(window);

        // render
        glClearColor(0.75f, 0.82f, 0.88f, 1.0f); // Light blue-grey gradient background (matching image exactly)
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shaderProgram);
        int colorLocation = glGetUniformLocation(shaderProgram, "colorInfo");
        unsigned int transformLoc = glGetUniformLocation(shaderProgram, "transform");

        // Base transformation matrix for entire boat
        glm::mat4 boatTransform = glm::mat4(1.0f);
        boatTransform = glm::translate(boatTransform, glm::vec3(boatTranslate_X, boatTranslate_Y, 0.0f));
        boatTransform = glm::rotate(boatTransform, glm::radians(boatRotateAngle), glm::vec3(0.0f, 0.0f, 1.0f));
        boatTransform = glm::scale(boatTransform, glm::vec3(boatScale_X, boatScale_Y, 1.0f));

        glBindVertexArray(VAO);

        // Draw each part with appropriate transformations
        for (int i = 0; i < numParts; i++) {
            glm::mat4 partTransform = boatTransform;
            
            // Apply part-specific transformations
            if (i == 21 || i == 22) { // Propellers - rotation (indices 21, 22)
                // Get propeller center position
                float centerX = (i == 21) ? -0.4f : 0.4f;
                float centerY = -0.54f;
                
                // Translate to center, rotate, translate back
                partTransform = glm::translate(partTransform, glm::vec3(centerX, centerY, 0.0f));
                partTransform = glm::rotate(partTransform, glm::radians(wheelRotateAngle), glm::vec3(0.0f, 0.0f, 1.0f));
                partTransform = glm::translate(partTransform, glm::vec3(-centerX, -centerY, 0.0f));
            }
            else if (i == 23) { // Door - translation (index 23)
                partTransform = glm::translate(partTransform, glm::vec3(doorTranslate_X, 0.0f, 0.0f));
            }
            else if ((i >= 7 && i <= 10) || (i >= 16 && i <= 17)) { // Windows - scaling
                // Get window center (approximate)
                float centerX = 0.0f;
                float centerY = (i >= 16 && i <= 17) ? 0.61f : 0.18f;
                if (i == 7) centerX = -0.505f;
                else if (i == 8) centerX = -0.305f;
                else if (i == 9) centerX = 0.305f;
                else if (i == 10) centerX = 0.505f;
                else if (i == 16) centerX = -0.265f;
                else if (i == 17) centerX = 0.265f;
                
                partTransform = glm::translate(partTransform, glm::vec3(centerX, centerY, 0.0f));
                partTransform = glm::scale(partTransform, glm::vec3(windowScale, windowScale, 1.0f));
                partTransform = glm::translate(partTransform, glm::vec3(-centerX, -centerY, 0.0f));
            }
            
            glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(partTransform));
            
            // Set colors for different parts - accurate to image description
            if (i == 0) { // Water surface (light blue)
                glUniform4fv(colorLocation, 1, glm::value_ptr(glm::vec4(0.6f, 0.75f, 0.9f, 1.0f))); // Light blue
            }
            else if (i == 1) { // Hull bottom keel (dark blue waterline stripe)
                glUniform4fv(colorLocation, 1, glm::value_ptr(glm::vec4(0.0f, 0.15f, 0.4f, 1.0f))); // Dark blue
            }
            else if (i == 2 || i == 3) { // Hull main body (pale lavender) - smooth rounded
                glUniform4fv(colorLocation, 1, glm::value_ptr(glm::vec4(0.87f, 0.78f, 0.96f, 1.0f))); // Soft pale lavender
            }
            else if (i == 4) { // Main deck surface
                glUniform4fv(colorLocation, 1, glm::value_ptr(glm::vec4(0.9f, 0.85f, 0.97f, 1.0f))); // Very light lavender
            }
            else if (i == 5 || i == 6 || i == 15) { // Main cabin and flybridge accent (peach/salmon)
                glUniform4fv(colorLocation, 1, glm::value_ptr(glm::vec4(1.0f, 0.8f, 0.7f, 1.0f))); // Light peach/salmon
            }
            else if ((i >= 7 && i <= 10) || (i >= 16 && i <= 17)) { // Windows (dark blue/black - reflective)
                glUniform4fv(colorLocation, 1, glm::value_ptr(glm::vec4(0.0f, 0.0f, 0.2f, 1.0f))); // Very dark blue/black
            }
            else if (i == 11 || i == 12) { // Portholes (oval-shaped, dark blue/black)
                glUniform4fv(colorLocation, 1, glm::value_ptr(glm::vec4(0.0f, 0.0f, 0.25f, 1.0f))); // Dark blue/black
            }
            else if (i == 13 || i == 14) { // Flybridge (white) - upper part of cabin
                glUniform4fv(colorLocation, 1, glm::value_ptr(glm::vec4(1.0f, 1.0f, 1.0f, 1.0f))); // Pure white
            }
            else if (i == 18) { // Railings (light grey/silver) - thin, curved up at bow
                glUniform4fv(colorLocation, 1, glm::value_ptr(glm::vec4(0.75f, 0.75f, 0.8f, 1.0f))); // Light grey/silver
            }
            else if (i == 19) { // Bow (sharply pointed, pale lavender)
                glUniform4fv(colorLocation, 1, glm::value_ptr(glm::vec4(0.87f, 0.78f, 0.96f, 1.0f))); // Pale lavender
            }
            else if (i == 20 || i == 21) { // Propellers (dark grey/metal)
                glUniform4fv(colorLocation, 1, glm::value_ptr(glm::vec4(0.2f, 0.2f, 0.25f, 1.0f))); // Dark grey metal
            }
            else if (i == 22) { // Door (brown/wood)
                glUniform4fv(colorLocation, 1, glm::value_ptr(glm::vec4(0.55f, 0.38f, 0.28f, 1.0f))); // Brown wood
            }
            else if (i == 23) { // Antenna (white, small, on flybridge)
                glUniform4fv(colorLocation, 1, glm::value_ptr(glm::vec4(1.0f, 1.0f, 1.0f, 1.0f))); // White
            }
            
            glDrawArrays(parts[i].drawMode, parts[i].startIndex, parts[i].count);
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // cleanup
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(shaderProgram);

    glfwTerminate();
    return 0;
}

void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
    
    // Whole boat transformations
    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS)
        boatRotateAngle += 1.0f;
    if (glfwGetKey(window, GLFW_KEY_T) == GLFW_PRESS)
        boatRotateAngle -= 1.0f;
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        boatTranslate_Y += 0.01f;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        boatTranslate_Y -= 0.01f;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        boatTranslate_X += 0.01f;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        boatTranslate_X -= 0.01f;
    if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS)
        boatScale_X += 0.01f;
    if (glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS)
        boatScale_X -= 0.01f;
    if (glfwGetKey(window, GLFW_KEY_Y) == GLFW_PRESS)
        boatScale_Y += 0.01f;
    if (glfwGetKey(window, GLFW_KEY_U) == GLFW_PRESS)
        boatScale_Y -= 0.01f;
    
    // Individual part transformations
    // Propeller rotation (Q/E keys)
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
        wheelRotateAngle += 2.0f;
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
        wheelRotateAngle -= 2.0f;
    
    // Door translation (F/G keys)
    if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS)
        doorTranslate_X += 0.01f;
    if (glfwGetKey(window, GLFW_KEY_G) == GLFW_PRESS)
        doorTranslate_X -= 0.01f;
    
    // Window scaling (Z/V keys)
    if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS)
        windowScale += 0.01f;
    if (glfwGetKey(window, GLFW_KEY_V) == GLFW_PRESS)
        windowScale -= 0.01f;
}

void framebuffer_size_callback(GLFWwindow* /*window*/, int width, int height)
{
    glViewport(0, 0, width, height);
}

