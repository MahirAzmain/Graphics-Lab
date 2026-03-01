#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <iostream>
#include <vector>
#include <string>
#include <cmath>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "shader.h"
#include "basic_camera.h"
#include "Rectangle.h"
#include "Cube.h"
#include "Cylinder.h"
#include "Sphere.h"
#include "Door.h"
#include "Window.h"
using namespace std;
using namespace glm;

const unsigned int SCR_WIDTH = 1500;
const unsigned int SCR_HEIGHT = 1000;

float deltaTime = 0.0f;
float lastFrame = 0.0f;

float eyeX = 0.0f, eyeY = 1.5f, eyeZ = 10.0f;
float lookAtX = 0.0f, lookAtY = 0.0f, lookAtZ = 0.0f;
glm::vec3 V = glm::vec3(0.0f, 1.0f, 0.0f);
BasicCamera basicCamera(eyeX, eyeY, eyeZ, lookAtX, lookAtY, lookAtZ, V);

float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xposIn, double yposIn);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
void processInput(GLFWwindow* window);
void printControlInstructions();

void checkLighting(Shader& shader);
void drawRoom(Shader& shader, mat4 model, float fanAngle);
void drawExerciseBike(Shader& shader, mat4 model, vec3 position, vec3 roomPosition);
void drawTreadmill(Shader& shader, mat4 model);
void drawStairClimber(Shader& shader, mat4 model, vec3 roomPosition, vec3 position, vec3 rotation);
void drawElipticalMachine(Shader& shader, mat4 model, vec3 roomPosition, vec3 position, vec3 rotation);
void drawFan(Shader& shader, mat4 model, float angle);
void setupLighting(Shader& shader);
void renderScene(Shader& shader, mat4 projection, mat4 view);

// Custom rotate function implementation
mat4 myRotate(mat4 matrix, float angle, vec3 axis) {
    // Normalize the axis
    axis = normalize(axis);
    float x = axis.x;
    float y = axis.y;
    float z = axis.z;
    
    float c = cos(angle);
    float s = sin(angle);
    float t = 1.0f - c;
    
    // Create rotation matrix using Rodrigues' rotation formula
    mat4 rotation = mat4(1.0f);
    
    rotation[0][0] = t * x * x + c;
    rotation[0][1] = t * x * y + s * z;
    rotation[0][2] = t * x * z - s * y;
    rotation[0][3] = 0.0f;
    
    rotation[1][0] = t * x * y - s * z;
    rotation[1][1] = t * y * y + c;
    rotation[1][2] = t * y * z + s * x;
    rotation[1][3] = 0.0f;
    
    rotation[2][0] = t * x * z + s * y;
    rotation[2][1] = t * y * z - s * x;
    rotation[2][2] = t * z * z + c;
    rotation[2][3] = 0.0f;
    
    rotation[3][0] = 0.0f;
    rotation[3][1] = 0.0f;
    rotation[3][2] = 0.0f;
    rotation[3][3] = 1.0f;
    
    return matrix * rotation;
}

bool exerciseBikeOn = false;
bool treadmillOn = false;
bool stairClimberOn = false;
bool ellipticalMachineOn = false;

bool doorOpen = false;
bool window1Open = false;

// Room - Start
Rectangle floor1;
Rectangle roof1;
Rectangle leftWall1;
Rectangle rightWall1;
Rectangle frontWall1;
Rectangle backWall1;

Door door1;
Window window1;

Rectangle rightWall11;
Rectangle rightWall12;
Rectangle rightWall13;

Rectangle leftWall11;
Rectangle leftWall12;
Rectangle leftWall13;

// Fan - Start
Rectangle fan_blade;
Cylinder fan_base;
// Fan - End

// Room - End

// Exercise Bike - Start
Cube exercise_bike_cube_11;
Cube exercise_bike_cube_12;
Cube exercise_bike_cube_13;
Cube exercise_bike_cube_14;

Cube exercise_bike_xbar_11;
Cube exercise_bike_xbar_12;

Cube exercise_bike_zbar_11;

Cube exercise_bike_ybar_11;
Cube exercise_bike_ybar_12;

Cube exercise_bike_ybar_21;

Cube exercise_bike_ybar_31;
Cube exercise_bike_ybar_32;

Cylinder exercise_bike_wheel;

Cylinder exercise_bike_seat;

Cylinder exercise_bike_xhandle;

Cylinder exercise_bike_yhandle1;
Cylinder exercise_bike_yhandle2;


Cylinder excrcise_bike_xpipe;

Cylinder exercise_bike_ypipe1;
Cylinder exercise_bike_ypipe2;

Cube exercise_bike_padel1;
Cube exercise_bike_padel2;
// Exercise Bike - End

float exercise_bike_wheel_angle = 0.0f;

// Treadmill animation
float treadmill_belt_angle = 0.0f;

// Treadmill - Start
Cube treadmill_cube_11;
Cube treadmill_cube_12;
Cube treadmill_cube_13;
Cube treadmill_cube_14;

Rectangle treadmill_zstadium1; 
Rectangle treadmill_zstadium2;
Rectangle treadmill_zstadium3;  
Rectangle treadmill_zstadium4;  

Cylinder treadmill_xcylinder1;  
Cylinder treadmill_xcylinder2;  

Rectangle treadmill_ybar1;      
Rectangle treadmill_ybar2;      

Cube treadmill_top;

Cylinder treadmill_zbar1;       
Cylinder treadmill_zbar2;       

Rectangle treadmill_belt;       

Cylinder stair_climber_top_cy1;

Cube stair_climber_top_cu11;

Cube stair_climber_back_cu1;
Cube stair_climber_front_cu1;

Cube stair_climber_stair1;
Cube stair_climber_stair2;
Cube stair_climber_stair3;
Cube stair_climber_stair4;
Cube stair_climber_stair5;
Cube stair_climber_stair6;

Cube stair_climber_top_cu1;

Cylinder stair_climber_left_cy1;
Cylinder stair_climber_right_cy1;

Cylinder stair_climber_left_cy2;
Cylinder stair_climber_right_cy2;

// Start Climber - End

vector<vec3> stair_climber_path;

int stair_climber_idx1 = 0;
glm::vec3 stair_climber_prev1 = glm::vec3(0.0f, 1.75f, -0.25f);
int stair_climber_idx2 = 100;
glm::vec3 stair_climber_prev2 = glm::vec3(0.0f, 1.25f, 0.25f);
int stair_climber_idx3 = 200;
glm::vec3 stair_climber_prev3 = glm::vec3(0.0f, 0.75f, 0.75f);
int stair_climber_idx4 = 300;
glm::vec3 stair_climber_prev4 = glm::vec3(0.0f, 0.25f, 0.25f);
int stair_climber_idx5 = 400;
glm::vec3 stair_climber_prev5 = glm::vec3(0.0f, 0.75f, -0.25f);
int stair_climber_idx6 = 500;
glm::vec3 stair_climber_prev6 = glm::vec3(0.0f, 1.25f, -0.75f);

// Eliptical Machine - Start

Cube eliptical_machine_left_zbar1;
Cube eliptical_machine_right_zbar1;

Cube eliptical_machine_left_ybar1;
Cube eliptical_machine_right_ybar1;

Cylinder eliptical_machine_left_cy1;
Cylinder eliptical_machine_right_cy1;

Cylinder eliptical_machine_mid_cyz1;

Cylinder eliptical_machine_mid_cyy1;
Cylinder eliptical_machine_mid_cyy2;

Cylinder eliptical_machine_mid_cyx1;
Cylinder eliptical_machine_mid_cyx2;
Cylinder eliptical_machine_mid_cyx3;
Cylinder eliptical_machine_mid_cyx4;

Cube eliptical_machine_left_xbar1;
Cube eliptical_machine_right_xbar1;

Cube eliptical_machine_mid_board;

// Eliptical Machine - End

vec3 eliptical_machine1_initial_position = vec3(0.0f, 0.0f, 0.0f);
vec3 eliptical_machine1_initial_position2 = vec3(0.0f, 0.0f, 0.0f);
vector<vec3> elliptical_path;
int eliptical_machine1_idx = 0;
float eliptical_machine1_angle = 0.0f;
float eliptical_machine1_angle2 = 25.0f;
float eliptical_machine1_angle3 = 0.0f;

Cylinder tubelight_room_1;

bool birdEyeViewEnabled = false;
float birdEyeHeight = 15.0f;
float birdEyeDistance = 20.0f;

vec3 orbitTarget = vec3(0.0f, 2.5f, 0.0f);
float orbitRadius = 15.0f;
float orbitAngleH = 0.0f;
float orbitAngleV = 25.0f;
bool orbitCameraEnabled = false;

float pitchSpeed = 45.0f;  
float yawSpeed = 45.0f;
float rollSpeed = 45.0f;

bool lightTogglePressed = false;
bool lightOn = true;

// Lighting system controls
bool directionalLightOn = true;
bool pointLightsOn = true;
bool spotLightOn = true;
bool ambientLightOn = true;
bool diffuseLightOn = true;
bool specularLightOn = true;

bool key1Pressed = false;
bool key2Pressed = false;
bool key3Pressed = false;
bool key5Pressed = false;
bool key6Pressed = false;
bool key7Pressed = false;

float fanRotationAngle = 0.0f;
bool fanRotating = false;
float fanRotationSpeed = 360.0f; 

bool xKeyPressed = false;
bool yKeyPressed = false;
bool zKeyPressed = false;
bool mKeyPressed = false;
bool wireframeMode = false;
bool fKeyPressed = false;
bool gKeyPressed = false;
bool bKeyPressed = false;
bool lKeyPressed = false;
bool num0KeyPressed = false;
bool num1KeyPressed = false;
bool num2KeyPressed = false;
bool num3KeyPressed = false;
bool num4KeyPressed = false;
bool tKeyPressed = false;  
bool uKeyPressed = false; 

bool savedViewValid = false;
vec3 savedEye;
vec3 savedLookAt;
vec3 savedUp;
float savedRoll = 0.0f;

int main()
{
    printControlInstructions();

    for (int i = 0; i <= 200; ++i) {
        float y = 0.75f - i * 0.005f;
        float z = -0.25f + i * 0.005f;
        stair_climber_path.push_back(glm::vec3(0.0f, y, z));
    }

    for (int i = 1; i <= 100; ++i) {
        float y = -0.25f - i * 0.005f;
        float z = 0.75f - i * 0.005f;
        stair_climber_path.push_back(glm::vec3(0.0f, y, z));
    }

    for (int i = 1; i < 200; ++i) {
        float y = -0.75f + i * 0.005f;
        float z = 0.25f - i * 0.005f;
        stair_climber_path.push_back(glm::vec3(0.0f, y, z));
    }

    for (int i = 1; i <= 100; ++i) {
        float y = 0.25f + i * 0.005f;
        float z = -0.75f + i * 0.005f;
        stair_climber_path.push_back(glm::vec3(0.0f, y, z));
    }

    for (int i = 0; i < 360; ++i) {
        float x = 0.0f;
        float y = 0.05f * sinf(glm::radians(i * 1.0f));
        float z = 0.15f * cosf(glm::radians(i * 1.0f));
        elliptical_path.push_back(glm::vec3(x, y, z));
    }
    reverse(elliptical_path.begin(), elliptical_path.end());

    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Gynmasium", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);

    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    glEnable(GL_DEPTH_TEST);

    Shader lightingShader("lighting.vs", "lighting.fs");
    Shader simpleColorShader("simpleColor.vs", "simpleColor.fs");

    // Room - Start
    vec3 floor_color = vec3(0.65f, 0.75f, 0.60f);
    floor1 = Rectangle(10.0f, 10.0f, floor_color, floor_color, floor_color, 32, 0, 5.0f, 5.0f);
    vec3 roof_color = vec3(0.5f, 0.4f, 0.4f);
    roof1 = Rectangle(10.0f, 10.0f, roof_color, roof_color, roof_color, 32, 0, 5.0f, 5.0f);
    vec3 wall_color = vec3(0.6f, 0.6f, 0.5f);
    leftWall1 = Rectangle(10.0f, 5.0f, wall_color, wall_color, wall_color, 32, 0, 5.0f, 2.5f);

    leftWall11 = Rectangle(4.0f, 5.0f, wall_color, wall_color, wall_color, 32, 0, 2.0f, 2.5f);
    leftWall12 = Rectangle(2.0f, 2.0f, wall_color, wall_color, wall_color, 32, 0, 1.0f, 1.0f);
    leftWall13 = Rectangle(4.0f, 5.0f, wall_color, wall_color, wall_color, 32, 0, 2.0f, 2.5f);

    rightWall1 = Rectangle(10.0f, 5.0f, wall_color, wall_color, wall_color, 32, 0, 5.0f, 2.5f);
    
    rightWall11 = Rectangle(4.0f, 5.0f, wall_color, wall_color, wall_color, 32, 0, 2.0f, 2.5f);
    rightWall12 = Rectangle(2.0f, 2.0f, wall_color, wall_color, wall_color, 32, 0, 1.0f, 1.0f);
    rightWall13 = Rectangle(4.0f, 5.0f, wall_color, wall_color, wall_color, 32, 0, 2.0f, 2.5f);

    frontWall1 = Rectangle(10.0f, 5.0f, wall_color, wall_color, wall_color, 32, 0, 5.0f, 2.5f);
    backWall1 = Rectangle(10.0f, 5.0f, wall_color, wall_color, wall_color, 32, 0, 5.0f, 2.5f);
    
    // Door and Windows
    vec3 door_color = vec3(1.0f, 0.8f, 0.6f);
    door1 = Door(door_color, door_color, door_color, 32.0f);
    vec3 window_color = vec3(0.5f, 0.8f, 1.0f);
    window1 = Window(window_color, window_color, window_color, 128.0f);
    
    // Fan - Start
    vec3 fan_blade_color = vec3(0.9f, 0.3f, 0.3f);
    fan_blade = Rectangle(3.0f, 1.0f, fan_blade_color, fan_blade_color, fan_blade_color, 32, 0, 1.0f, 1.0f);
    vec3 fan_base_color = vec3(0.3f, 0.3f, 0.3f);
    fan_base = Cylinder(0.5f, 0.5f, 0.2f, 100, 36, fan_base_color, fan_base_color, fan_base_color, 32, 0, 0, 0);
    // Fan - End
    
    // Room - End

    vec3 bike_dark_color = vec3(0.1f, 0.1f, 0.1f);
    exercise_bike_cube_11 = Cube(0.2f, 0.3f, 0.3f, bike_dark_color, bike_dark_color, bike_dark_color, 32, 0, 0, 0, 0, 0, 0);
    exercise_bike_cube_12 = Cube(0.2f, 0.3f, 0.3f, bike_dark_color, bike_dark_color, bike_dark_color, 32, 0, 0, 0, 0, 0, 0);
    exercise_bike_cube_13 = Cube(0.2f, 0.3f, 0.3f, bike_dark_color, bike_dark_color, bike_dark_color, 32, 0, 0, 0, 0, 0, 0);
    exercise_bike_cube_14 = Cube(0.2f, 0.3f, 0.3f, bike_dark_color, bike_dark_color, bike_dark_color, 32, 0, 0, 0, 0, 0, 0);

    vec3 bike_bar_color = vec3(0.15f, 0.15f, 0.15f);
    exercise_bike_xbar_11 = Cube(1.4f, 0.2f, 0.2f, bike_bar_color, bike_bar_color, bike_bar_color, 32, 0, 0, 0, 0, 0, 0);
    exercise_bike_xbar_12 = Cube(1.4f, 0.2f, 0.2f, bike_bar_color, bike_bar_color, bike_bar_color, 32, 0, 0, 0, 0, 0, 0);

    exercise_bike_zbar_11 = Cube(0.2f, 0.2f, 2.6f, bike_bar_color, bike_bar_color, bike_bar_color, 32, 0, 0, 0, 0, 0, 0);

    exercise_bike_ybar_11 = Cube(0.2f, 1.8f, 0.2f, bike_bar_color, bike_bar_color, bike_bar_color, 32, 0, 0, 0, 0, 0, 0);
    exercise_bike_ybar_12 = Cube(0.2f, 1.8f, 0.2f, bike_bar_color, bike_bar_color, bike_bar_color, 32, 0, 0, 0, 0, 0, 0);

    exercise_bike_ybar_21 = Cube(0.2f, 2.5f, 0.2f, bike_bar_color, bike_bar_color, bike_bar_color, 32, 0, 0, 0, 0, 0, 0);

    exercise_bike_ybar_31 = Cube(0.2f, 1.0f, 0.2f, bike_bar_color, bike_bar_color, bike_bar_color, 32, 0, 0, 0, 0, 0, 0);
    exercise_bike_ybar_32 = Cube(0.2f, 1.4f, 0.2f, bike_bar_color, bike_bar_color, bike_bar_color, 32, 0, 0, 0, 0, 0, 0);

    vec3 bike_wheel_color = vec3(0.15f, 0.15f, 0.15f);
    exercise_bike_wheel = Cylinder(0.5f, 0.5f, 0.08f, 100, 36, bike_wheel_color, bike_wheel_color, bike_wheel_color, 32, 0, 0, 0);

    exercise_bike_seat = Cylinder(0.3f, 0.3f, 0.1f, 100, 36, bike_dark_color, bike_dark_color, bike_dark_color, 32, 0, 0, 0);

    vec3 bike_handle_color = vec3(0.2f, 0.2f, 0.2f);
    exercise_bike_xhandle = Cylinder(0.05f, 0.05f, 1.0f, 100, 36, bike_handle_color, bike_handle_color, bike_handle_color, 32, 0, 0, 0);

    exercise_bike_yhandle1 = Cylinder(0.05f, 0.05f, 0.5f, 100, 36, bike_handle_color, bike_handle_color, bike_handle_color, 32, 0, 0, 0);
    exercise_bike_yhandle2 = Cylinder(0.05f, 0.05f, 0.5f, 100, 36, bike_handle_color, bike_handle_color, bike_handle_color, 32, 0, 0, 0);


    vec3 bike_pipe_color = vec3(0.35f, 0.35f, 0.4f);
    excrcise_bike_xpipe = Cylinder(0.05f, 0.05f, 0.6f, 100, 36, bike_pipe_color, bike_pipe_color, bike_pipe_color, 32, 0, 0, 0);

    exercise_bike_ypipe1 = Cylinder(0.05f, 0.05f, 0.5f, 100, 36, bike_pipe_color, bike_pipe_color, bike_pipe_color, 32, 0, 0, 0);
    exercise_bike_ypipe2 = Cylinder(0.05f, 0.05f, 0.5f, 100, 36, bike_pipe_color, bike_pipe_color, bike_pipe_color, 32, 0, 0, 0);

    vec3 bike_pedal_color = vec3(0.3f, 0.3f, 0.3f);
    exercise_bike_padel1 = Cube(0.3f, 0.1f, 0.2f, bike_pedal_color, bike_pedal_color, bike_pedal_color, 32, 0, 0, 0, 0, 0, 0);
    exercise_bike_padel2 = Cube(0.3f, 0.1f, 0.2f, bike_pedal_color, bike_pedal_color, bike_pedal_color, 32, 0, 0, 0, 0, 0, 0);
    // Exercise Bike - End


    vec3 t_color_dark = vec3(0.18f, 0.18f, 0.18f);

    treadmill_cube_11 = Cube(0.15f, 0.12f, 0.25f, t_color_dark, t_color_dark, t_color_dark, 32, 0, 0, 0, 0, 0, 0);
    treadmill_cube_12 = Cube(0.15f, 0.12f, 0.25f, t_color_dark, t_color_dark, t_color_dark, 32, 0, 0, 0, 0, 0, 0);
    treadmill_cube_13 = Cube(0.15f, 0.12f, 0.25f, t_color_dark, t_color_dark, t_color_dark, 32, 0, 0, 0, 0, 0, 0);
    treadmill_cube_14 = Cube(0.15f, 0.12f, 0.25f, t_color_dark, t_color_dark, t_color_dark, 32, 0, 0, 0, 0, 0, 0);
    vec3 t_color = vec3(0.18f, 0.18f, 0.18f);
    treadmill_zstadium1 = Rectangle(1.6f, 0.08f, t_color, t_color, t_color, 32, 0, 1.0f, 1.0f);
    treadmill_zstadium2 = Rectangle(1.6f, 0.08f, t_color, t_color, t_color, 32, 0, 1.0f, 1.0f);
    vec3 t_track_color = vec3(0.2f, 0.2f, 0.2f);
    treadmill_zstadium3 = Rectangle(1.6f, 0.65f, t_track_color, t_track_color, t_track_color, 32, 0, 1.0f, 1.0f);
    treadmill_zstadium4 = Rectangle(0.2f, 0.65f, t_color, t_color, t_color, 32, 0, 1.0f, 1.0f);
    treadmill_ybar1 = Rectangle(1.0f, 0.05f, t_color, t_color, t_color, 32, 0, 1.0f, 1.0f);
    treadmill_ybar2 = Rectangle(1.0f, 0.05f, t_color, t_color, t_color, 32, 0, 1.0f, 1.0f);
    treadmill_xcylinder1 = Cylinder(0.035f, 0.035f, 0.8f, 100, 36, t_color_dark, t_color_dark, t_color_dark, 32, 0, 0, 0);
    treadmill_xcylinder2 = Cylinder(0.035f, 0.035f, 0.8f, 100, 36, t_color_dark, t_color_dark, t_color_dark, 32, 0, 0, 0);
    treadmill_top = Cube(0.75f, 0.3f, 0.1f, t_color_dark, t_color_dark, t_color_dark, 32, 0, 0, 0, 0, 0, 0);
    treadmill_zbar1 = Cylinder(0.035f, 0.035f, 0.5f, 100, 36, t_color_dark, t_color_dark, t_color_dark, 32, 0, 0, 0);
    treadmill_zbar2 = Cylinder(0.035f, 0.035f, 0.5f, 100, 36, t_color_dark, t_color_dark, t_color_dark, 32, 0, 0, 0);
    vec3 belt_color = vec3(0.1f, 0.1f, 0.1f);
    treadmill_belt = Rectangle(1.6f, 0.65f, belt_color, belt_color, belt_color, 32, 0, 1.0f, 1.0f);
    // Treadmill - End

    vec3 stair_color = vec3(0.1f, 0.1f, 0.1f);
        vec3 stair_frame_color = vec3(0.15f, 0.15f, 0.15f);
        vec3 stair_pipe_color = vec3(0.3f, 0.3f, 0.35f);
    stair_climber_stair1 = Cube(1.4f, 0.5f, 0.5f, stair_color, stair_color, stair_color, 32, 0, 0, 0, 0, 0, 0);
    stair_climber_stair2 = Cube(1.4f, 0.5f, 0.5f, stair_color, stair_color, stair_color, 32, 0, 0, 0, 0, 0, 0);
    stair_climber_stair3 = Cube(1.4f, 0.5f, 0.5f, stair_color, stair_color, stair_color, 32, 0, 0, 0, 0, 0, 0);
    stair_climber_stair4 = Cube(1.4f, 0.5f, 0.5f, stair_color, stair_color, stair_color, 32, 0, 0, 0, 0, 0, 0);
    stair_climber_stair5 = Cube(1.4f, 0.5f, 0.5f, stair_color, stair_color, stair_color, 32, 0, 0, 0, 0, 0, 0);
    stair_climber_stair6 = Cube(1.4f, 0.5f, 0.5f, stair_color, stair_color, stair_color, 32, 0, 0, 0, 0, 0, 0);
    stair_climber_top_cu1 = Cube(1.6f, 0.1f, 0.6f, stair_frame_color, stair_frame_color, stair_frame_color, 32, 0, 0, 0, 0, 0, 0);
    stair_climber_back_cu1 = Cube(1.6f, 2.1f, 0.1f, stair_frame_color, stair_frame_color, stair_frame_color, 32, 0, 0, 0, 0, 0, 0);
    stair_climber_front_cu1 = Cube(1.6f, 0.4f, 0.4f, stair_frame_color, stair_frame_color, stair_frame_color, 32, 0, 0, 0, 0, 0, 0);
    stair_climber_top_cy1 = Cylinder(0.08f, 0.08f, 1.0f, 100, 36, stair_pipe_color, stair_pipe_color, stair_pipe_color, 32, 0, 0, 0);
    stair_climber_top_cu11 = Cube(0.8f, 0.4f, 0.1f, stair_frame_color, stair_frame_color, stair_frame_color, 32, 0, 0, 0, 0, 0, 0);
    stair_climber_left_cy1 = Cylinder(0.04f, 0.04f, 1.5f, 100, 36, stair_pipe_color, stair_pipe_color, stair_pipe_color, 32, 0, 0, 0);
    stair_climber_right_cy1 = Cylinder(0.04f, 0.04f, 1.5f, 100, 36, stair_pipe_color, stair_pipe_color, stair_pipe_color, 32, 0, 0, 0);
    stair_climber_left_cy2 = Cylinder(0.04f, 0.04f, 0.4f, 100, 36, stair_pipe_color, stair_pipe_color, stair_pipe_color, 32, 0, 0, 0);
    stair_climber_right_cy2 = Cylinder(0.04f, 0.04f, 0.4f, 100, 36, stair_pipe_color, stair_pipe_color, stair_pipe_color, 32, 0, 0, 0);
    // Stair Climber - End
    vec3 elliptical_bar_color = vec3(0.1f, 0.1f, 0.1f);
    vec3 elliptical_wheel_color = vec3(0.2f, 0.2f, 0.2f);
    vec3 elliptical_chrome_color = vec3(0.8f, 0.8f, 0.8f);

    // Elliptical Machine - Start

    eliptical_machine_left_zbar1 = Cube(0.05f, 0.05f, 1.1f, elliptical_bar_color, elliptical_bar_color, elliptical_bar_color, 32, 0, 0, 0, 0, 0, 0);
    eliptical_machine_right_zbar1 = Cube(0.05f, 0.05f, 1.1f, elliptical_bar_color, elliptical_bar_color, elliptical_bar_color, 32, 0, 0, 0, 0, 0, 0);

    eliptical_machine_left_ybar1 = Cube(0.05f, 1.0f, 0.05f, elliptical_bar_color, elliptical_bar_color, elliptical_bar_color, 32, 0, 0, 0, 0, 0, 0);
    eliptical_machine_right_ybar1 = Cube(0.05f, 1.0f, 0.05f, elliptical_bar_color, elliptical_bar_color, elliptical_bar_color, 32, 0, 0, 0, 0, 0, 0);

    eliptical_machine_left_cy1 = Cylinder(0.2f, 0.2f, 0.05f, 100, 36, elliptical_wheel_color, elliptical_wheel_color, elliptical_wheel_color, 32, 0, 0, 0);
    eliptical_machine_right_cy1 = Cylinder(0.2f, 0.2f, 0.05f, 100, 36, elliptical_wheel_color, elliptical_wheel_color, elliptical_wheel_color, 32, 0, 0, 0);

    eliptical_machine_mid_cyz1 = Cylinder(0.025f, 0.025f, 1.2f, 100, 36, elliptical_chrome_color, elliptical_chrome_color, elliptical_chrome_color, 32, 0, 0, 0);
    
    eliptical_machine_mid_cyy1 = Cylinder(0.025f, 0.025f, 1.0f, 100, 36, elliptical_chrome_color, elliptical_chrome_color, elliptical_chrome_color, 32, 0, 0, 0);
    eliptical_machine_mid_cyy2 = Cylinder(0.025f, 0.025f, 0.25f, 100, 36, elliptical_chrome_color, elliptical_chrome_color, elliptical_chrome_color, 32, 0, 0, 0);
    
    eliptical_machine_mid_cyx1 = Cylinder(0.025f, 0.025f, 0.5f, 100, 36, elliptical_chrome_color, elliptical_chrome_color, elliptical_chrome_color, 32, 0, 0, 0);
    eliptical_machine_mid_cyx2 = Cylinder(0.025f, 0.025f, 0.5f, 100, 36, elliptical_chrome_color, elliptical_chrome_color, elliptical_chrome_color, 32, 0, 0, 0);
    eliptical_machine_mid_cyx3 = Cylinder(0.015f, 0.015f, 0.35f, 100, 36, elliptical_chrome_color, elliptical_chrome_color, elliptical_chrome_color, 32, 0, 0, 0);
    eliptical_machine_mid_cyx4 = Cylinder(0.015f, 0.015f, 0.4f, 100, 36, elliptical_chrome_color, elliptical_chrome_color, elliptical_chrome_color, 32, 0, 0, 0);

    eliptical_machine_left_xbar1 = Cube(0.1f, 0.06f, 0.15f, vec3(0.05f, 0.05f, 0.05f), vec3(0.1f, 0.1f, 0.1f), vec3(0.15f, 0.15f, 0.15f), 32, 0, 0, 0, 0, 0, 0);
    eliptical_machine_right_xbar1 = Cube(0.1f, 0.06f, 0.15f, vec3(0.05f, 0.05f, 0.05f), vec3(0.1f, 0.1f, 0.1f), vec3(0.15f, 0.15f, 0.15f), 32, 0, 0, 0, 0, 0, 0);
    eliptical_machine_mid_board = Cube(0.25f, 0.02f, 0.15f, vec3(0.05f, 0.05f, 0.05f), vec3(0.1f, 0.1f, 0.1f), vec3(0.15f, 0.15f, 0.15f), 32, 0, 0, 0, 0, 0, 0);
    // Eliptical Machine - End


    tubelight_room_1 = Cylinder(0.05f, 0.05f, 2.0f, 1, 36, vec3(0.1f, 0.1f, 0.1f), vec3(0.2f, 0.2f, 0.2f), vec3(0.05f, 0.05f, 0.05f), 32, 0, 0, 0);
    while (!glfwWindowShouldClose(window))
    {
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        eliptical_machine_left_zbar1 = Cube(0.05f, 0.05f, 1.1f, elliptical_bar_color, elliptical_bar_color, elliptical_bar_color, 32, 0, 0, 0, 0, 0, 0);
        eliptical_machine_right_zbar1 = Cube(0.05f, 0.05f, 1.1f, elliptical_bar_color, elliptical_bar_color, elliptical_bar_color, 32, 0, 0, 0, 0, 0, 0);
        eliptical_machine_left_ybar1 = Cube(0.05f, 1.0f, 0.05f, elliptical_bar_color, elliptical_bar_color, elliptical_bar_color, 32, 0, 0, 0, 0, 0, 0);
        eliptical_machine_right_ybar1 = Cube(0.05f, 1.0f, 0.05f, elliptical_bar_color, elliptical_bar_color, elliptical_bar_color, 32, 0, 0, 0, 0, 0, 0);
        processInput(window);

       // if (fanRotating) {
           // fanRotationAngle += fanRotationSpeed * deltaTime;
           // if (fanRotationAngle > 360.0f) fanRotationAngle -= 360.0f;
       // }

        if (wireframeMode) {
            glad_glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        } else {
            glad_glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        }

        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


        glm::mat4 projection = glm::perspective(glm::radians(basicCamera.Zoom), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);

        if (birdEyeViewEnabled) {
            vec3 centerOfScene = vec3(0.0f, 0.0f, 0.0f);
            basicCamera.eye = centerOfScene + vec3(0.0f, birdEyeHeight, 0.0f);
            basicCamera.lookAt = centerOfScene;
            basicCamera.direction = glm::normalize(basicCamera.lookAt - basicCamera.eye);
            basicCamera.V = vec3(0.0f, 0.0f, -1.0f);
            basicCamera.Roll = 0.0f;
        }

        if (orbitCameraEnabled) {
            basicCamera.lookAt = orbitTarget;
            basicCamera.direction = glm::normalize(basicCamera.lookAt - basicCamera.eye);
            basicCamera.V = vec3(0.0f, 1.0f, 0.0f);
        }
        
        glm::mat4 view = basicCamera.createViewMatrix();
        
        // ========== 4-VIEWPORT RENDERING ==========
        // Divide screen into 4 equal parts with different lighting modes
        
        int halfWidth = SCR_WIDTH / 2;
        int halfHeight = SCR_HEIGHT / 2;
        
        // ========== TOP-LEFT: COMBINED LIGHTING ==========
        glViewport(0, halfHeight, halfWidth, halfHeight);
        lightingShader.use();
        lightingShader.setMat4("projection", projection);
        lightingShader.setMat4("view", view);
        lightingShader.setVec3("viewPos", basicCamera.eye);
        lightingShader.setBool("directionalLightOn", directionalLightOn);
        lightingShader.setBool("pointLightsOn", pointLightsOn);
        lightingShader.setBool("spotLightOn", spotLightOn);
        lightingShader.setBool("ambientOn", ambientLightOn);
        lightingShader.setBool("diffuseOn", diffuseLightOn);
        lightingShader.setBool("specularOn", specularLightOn);
        setupLighting(lightingShader);
        renderScene(lightingShader, projection, view);
        
        // ========== TOP-RIGHT: AMBIENT ONLY ==========
        glViewport(halfWidth, halfHeight, halfWidth, halfHeight);
        lightingShader.use();
        lightingShader.setBool("directionalLightOn", directionalLightOn);
        lightingShader.setBool("pointLightsOn", pointLightsOn);
        lightingShader.setBool("spotLightOn", spotLightOn);
        lightingShader.setBool("ambientOn", true);
        lightingShader.setBool("diffuseOn", false);
        lightingShader.setBool("specularOn", false);
        renderScene(lightingShader, projection, view);
        
        // ========== BOTTOM-LEFT: DIFFUSIVE ONLY ==========
        glViewport(0, 0, halfWidth, halfHeight);
        lightingShader.use();
        lightingShader.setBool("directionalLightOn", directionalLightOn);
        lightingShader.setBool("pointLightsOn", pointLightsOn);
        lightingShader.setBool("spotLightOn", spotLightOn);
        lightingShader.setBool("ambientOn", false);
        lightingShader.setBool("diffuseOn", true);
        lightingShader.setBool("specularOn", false);
        renderScene(lightingShader, projection, view);
        
        // ========== BOTTOM-RIGHT: DIRECTIONAL ONLY ==========
        glViewport(halfWidth, 0, halfWidth, halfHeight);
        lightingShader.use();
        lightingShader.setBool("directionalLightOn", true);
        lightingShader.setBool("pointLightsOn", false);
        lightingShader.setBool("spotLightOn", false);
        lightingShader.setBool("ambientOn", ambientLightOn);
        lightingShader.setBool("diffuseOn", diffuseLightOn);
        lightingShader.setBool("specularOn", specularLightOn);
        renderScene(lightingShader, projection, view);
        
        // Reset viewport to full screen
        glViewport(0, 0, SCR_WIDTH, SCR_HEIGHT);


        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}
void printControlInstructions() {
    cout << "\n========== GYMNASIUM CONTROLS ==========" << endl;
    cout << "\n1. LIGHTING CONTROLS:" << endl;
    cout << "   Key 1 - Toggle Directional Light On/Off" << endl;
    cout << "   Key 2 - Toggle Point Lights On/Off" << endl;
    cout << "   Key 3 - Toggle Spot Light On/Off" << endl;
    cout << "   Key 5 - Toggle Ambient Light Component" << endl;
    cout << "   Key 6 - Toggle Diffuse Light Component" << endl;
    cout << "   Key 7 - Toggle Specular Light Component" << endl;
    
    cout << "\n2. VIEWPORT MODES (4 equal parts):" << endl;
    cout << "   Top-Left: Combined Lighting" << endl;
    cout << "   Top-Right: Ambient Only" << endl;
    cout << "   Bottom-Left: Diffusive Only" << endl;
    cout << "   Bottom-Right: Directional Only" << endl;
    
    cout << "\n3. VIEWING TRANSFORMATION:" << endl;
    cout << "   B - Toggle Bird's Eye View" << endl;
    cout << "   F - Toggle Orbit Camera" << endl;
    
    cout << "\n4. CAMERA ROTATIONS:" << endl;
    cout << "   X - Pitch (hold Shift to invert)" << endl;
    cout << "   Y - Yaw (hold Shift to invert)" << endl;
    cout << "   Z - Roll (hold Shift to invert)" << endl;
    
    cout << "\n5. FLYING SIMULATOR MOVEMENT:" << endl;
    cout << "   W - Move Forward" << endl;
    cout << "   S - Move Backward" << endl;
    cout << "   A - Move Left" << endl;
    cout << "   D - Move Right" << endl;
    cout << "   E - Move Up" << endl;
    cout << "   R - Move Down" << endl;
    
    cout << "\n6. EQUIPMENT SIMULATION:" << endl;
    cout << "   0 - Toggle Exercise Bike Animation" << endl;
    cout << "   9 - Toggle Treadmill Animation" << endl;
    cout << "   8 - Toggle Stair Climber Animation" << endl;
    cout << "   4 - Toggle Elliptical Machine Animation" << endl;
    
    cout << "\n7. OTHER CONTROLS:" << endl;
    cout << "   G - Toggle Fan Rotation" << endl;
    cout << "   T - Toggle Door Open/Close" << endl;
    cout << "   U - Toggle Window Open/Close" << endl;
    cout << "   M - Toggle Wireframe Mode" << endl;
    
    cout << "\nESC - Exit Program" << endl;
    cout << "\n========================================\n" << endl;
}

void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    
    glm::vec3 forward = glm::normalize(basicCamera.direction);
    glm::vec3 right = glm::normalize(glm::cross(forward, basicCamera.V));

   
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        basicCamera.eye += forward * basicCamera.MovementSpeed * deltaTime;
    }
    
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        basicCamera.eye -= forward * basicCamera.MovementSpeed * deltaTime;
    }
    
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        basicCamera.eye -= right * basicCamera.MovementSpeed * deltaTime;
    }
   
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        basicCamera.eye += right * basicCamera.MovementSpeed * deltaTime;
    }
    
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) {
        basicCamera.eye += basicCamera.V * basicCamera.MovementSpeed * deltaTime;
    }
    
    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS) {
        basicCamera.eye -= basicCamera.V * basicCamera.MovementSpeed * deltaTime;
    }
    basicCamera.RefreshLookAt();

   
    bool shiftHeld = glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_RIGHT_SHIFT) == GLFW_PRESS;
    float directionSign = shiftHeld ? -1.0f : 1.0f;

    if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS) {
        basicCamera.ProcessKeyboardOrientation(0.0f, pitchSpeed * deltaTime * directionSign, 0.0f);
    }
    if (glfwGetKey(window, GLFW_KEY_Y) == GLFW_PRESS) {
        basicCamera.ProcessKeyboardOrientation(yawSpeed * deltaTime * directionSign, 0.0f, 0.0f);
    }
    if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS) {
        basicCamera.ProcessKeyboardOrientation(0.0f, 0.0f, rollSpeed * deltaTime * directionSign);
    }


    if (glfwGetKey(window, GLFW_KEY_B) == GLFW_PRESS) {
        if (!bKeyPressed) {
            if (!savedViewValid) {
                savedEye = basicCamera.eye;
                savedLookAt = basicCamera.lookAt;
                savedUp = basicCamera.V;
                savedRoll = basicCamera.Roll;
                savedViewValid = true;
            }
            birdEyeViewEnabled = !birdEyeViewEnabled;
            if (birdEyeViewEnabled) {
                orbitCameraEnabled = false;
            }
            bKeyPressed = true;
        }
    }
    if (glfwGetKey(window, GLFW_KEY_B) == GLFW_RELEASE) {
        bKeyPressed = false;
    }

    if (glfwGetKey(window, GLFW_KEY_M) == GLFW_PRESS) {
        if (!mKeyPressed) {
            wireframeMode = !wireframeMode;
            mKeyPressed = true;
        }
    }
    if (glfwGetKey(window, GLFW_KEY_M) == GLFW_RELEASE) {
        mKeyPressed = false;
    }

    if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS) {
        if (!fKeyPressed) {
            if (!savedViewValid) {
                savedEye = basicCamera.eye;
                savedLookAt = basicCamera.lookAt;
                savedUp = basicCamera.V;
                savedRoll = basicCamera.Roll;
                savedViewValid = true;
            }
            orbitCameraEnabled = !orbitCameraEnabled;
            if (orbitCameraEnabled) {
                birdEyeViewEnabled = false;
            }
            fKeyPressed = true;
        }
    }
    if (glfwGetKey(window, GLFW_KEY_F) == GLFW_RELEASE) {
        fKeyPressed = false;
    }

    if (orbitCameraEnabled) {
        orbitAngleH += 30.0f * deltaTime;  
        if (orbitAngleH > 360.0f) orbitAngleH -= 360.0f;
        
        float radH = radians(orbitAngleH);
        float radV = radians(orbitAngleV);
        
        basicCamera.eye = orbitTarget + vec3(
            orbitRadius * cos(radV) * sin(radH),
            orbitRadius * sin(radV),
            orbitRadius * cos(radV) * cos(radH)
        );
        basicCamera.direction = glm::normalize(orbitTarget - basicCamera.eye);
        basicCamera.lookAt = orbitTarget;
        basicCamera.V = vec3(0.0f, 1.0f, 0.0f);
    }

    if (!birdEyeViewEnabled && !orbitCameraEnabled && savedViewValid) {
        basicCamera.eye = savedEye;
        basicCamera.lookAt = savedLookAt;
        basicCamera.V = savedUp;
        basicCamera.Roll = savedRoll;
        basicCamera.direction = glm::normalize(basicCamera.lookAt - basicCamera.eye);
        savedViewValid = false;
    }

    if (glfwGetKey(window, GLFW_KEY_G) == GLFW_PRESS) {
        if (!gKeyPressed) {
            fanRotating = !fanRotating;
            gKeyPressed = true;
        }
    }
    if (glfwGetKey(window, GLFW_KEY_G) == GLFW_RELEASE) {
        gKeyPressed = false;
    }

    // Lighting toggles (keys 1, 2, 3, 5, 6, 7)
    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) {
        if (!key1Pressed) {
            directionalLightOn = !directionalLightOn;
            cout << "Directional Light: " << (directionalLightOn ? "ON" : "OFF") << endl;
            key1Pressed = true;
        }
    }
    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_RELEASE) {
        key1Pressed = false;
    }

    if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) {
        if (!key2Pressed) {
            pointLightsOn = !pointLightsOn;
            cout << "Point Lights: " << (pointLightsOn ? "ON" : "OFF") << endl;
            key2Pressed = true;
        }
    }
    if (glfwGetKey(window, GLFW_KEY_2) == GLFW_RELEASE) {
        key2Pressed = false;
    }

    if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS) {
        if (!key3Pressed) {
            spotLightOn = !spotLightOn;
            cout << "Spot Light: " << (spotLightOn ? "ON" : "OFF") << endl;
            key3Pressed = true;
        }
    }
    if (glfwGetKey(window, GLFW_KEY_3) == GLFW_RELEASE) {
        key3Pressed = false;
    }
    
    if (glfwGetKey(window, GLFW_KEY_5) == GLFW_PRESS) {
        if (!key5Pressed) {
            ambientLightOn = !ambientLightOn;
            cout << "Ambient Light: " << (ambientLightOn ? "ON" : "OFF") << endl;
            key5Pressed = true;
        }
    }
    if (glfwGetKey(window, GLFW_KEY_5) == GLFW_RELEASE) {
        key5Pressed = false;
    }
    
    if (glfwGetKey(window, GLFW_KEY_6) == GLFW_PRESS) {
        if (!key6Pressed) {
            diffuseLightOn = !diffuseLightOn;
            cout << "Diffuse Light: " << (diffuseLightOn ? "ON" : "OFF") << endl;
            key6Pressed = true;
        }
    }
    if (glfwGetKey(window, GLFW_KEY_6) == GLFW_RELEASE) {
        key6Pressed = false;
    }
    
    if (glfwGetKey(window, GLFW_KEY_7) == GLFW_PRESS) {
        if (!key7Pressed) {
            specularLightOn = !specularLightOn;
            cout << "Specular Light: " << (specularLightOn ? "ON" : "OFF") << endl;
            key7Pressed = true;
        }
    }
    if (glfwGetKey(window, GLFW_KEY_7) == GLFW_RELEASE) {
        key7Pressed = false;
    }

    // Equipment toggles (0, 9, 8, 4)
    if (glfwGetKey(window, GLFW_KEY_0) == GLFW_PRESS) {
        if (!num0KeyPressed) {
            exerciseBikeOn = !exerciseBikeOn;
            num0KeyPressed = true;
        }
    }
    if (glfwGetKey(window, GLFW_KEY_0) == GLFW_RELEASE) {
        num0KeyPressed = false;
    }

    if (glfwGetKey(window, GLFW_KEY_9) == GLFW_PRESS) {
        if (!num1KeyPressed) {
            treadmillOn = !treadmillOn;
            num1KeyPressed = true;
        }
    }
    if (glfwGetKey(window, GLFW_KEY_9) == GLFW_RELEASE) {
        num1KeyPressed = false;
    }

    if (glfwGetKey(window, GLFW_KEY_8) == GLFW_PRESS) {
        if (!num2KeyPressed) {
            stairClimberOn = !stairClimberOn;
            num2KeyPressed = true;
        }
    }
    if (glfwGetKey(window, GLFW_KEY_8) == GLFW_RELEASE) {
        num2KeyPressed = false;
    }

    if (glfwGetKey(window, GLFW_KEY_4) == GLFW_PRESS) {
        if (!num4KeyPressed) {
            ellipticalMachineOn = !ellipticalMachineOn;
            num4KeyPressed = true;
        }
    }
    if (glfwGetKey(window, GLFW_KEY_4) == GLFW_RELEASE) {
        num4KeyPressed = false;
    }

    if (glfwGetKey(window, GLFW_KEY_T) == GLFW_PRESS) {
        if (!tKeyPressed) {
            doorOpen = !doorOpen;
            tKeyPressed = true;
        }
    }
    if (glfwGetKey(window, GLFW_KEY_T) == GLFW_RELEASE) {
        tKeyPressed = false;
    }

    float targetDoorAngle = doorOpen ? 90.0f : 0.0f;
    float currentDoorAngle = door1.getOpenAngle();
    float doorSpeed = 120.0f;  
    if (abs(currentDoorAngle - targetDoorAngle) > 0.1f) {
        if (currentDoorAngle < targetDoorAngle) {
            door1.setOpenAngle(currentDoorAngle + doorSpeed * deltaTime);
        } else {
            door1.setOpenAngle(currentDoorAngle - doorSpeed * deltaTime);
        }
    } else {
        door1.setOpenAngle(targetDoorAngle);
    }

    if (glfwGetKey(window, GLFW_KEY_U) == GLFW_PRESS) {
        if (!uKeyPressed) {
            window1Open = !window1Open;
            uKeyPressed = true;
        }
    }
    if (glfwGetKey(window, GLFW_KEY_U) == GLFW_RELEASE) {
        uKeyPressed = false;
    }

    float targetWindow1Angle = window1Open ? 45.0f : 0.0f;
    float currentWindow1Angle = window1.getOpenAngle();
    float windowSpeed = 90.0f;  
    if (abs(currentWindow1Angle - targetWindow1Angle) > 0.1f) {
        if (currentWindow1Angle < targetWindow1Angle) {
            window1.setOpenAngle(currentWindow1Angle + windowSpeed * deltaTime);
        } else {
            window1.setOpenAngle(currentWindow1Angle - windowSpeed * deltaTime);
        }
    } else {
        window1.setOpenAngle(targetWindow1Angle);
    }


}
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}
void mouse_callback(GLFWwindow* window, double xposIn, double yposIn)
{
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;

    lastX = xpos;
    lastY = ypos;

    basicCamera.ProcessMouseMovement(xoffset, yoffset);
}
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    basicCamera.ProcessMouseScroll(static_cast<float>(yoffset));
}


void drawRoom(Shader& shader, mat4 model, float fanRotationAngle) {
    
    floor1.drawColor(shader, model);
    
    // Roof at height 5.0
    mat4 roofModel = translate(model, vec3(0.0f, 5.0f, 0.0f));
    roofModel = rotate(roofModel, radians(180.0f), vec3(1.0f, 0.0f, 0.0f));
    roof1.drawColor(shader, roofModel);
    
    // Front wall (facing -Z)
    mat4 frontWall1Model = translate(model, vec3(0.0f, 2.5f, -5.0f));
    frontWall1Model = rotate(frontWall1Model, radians(90.0f), vec3(1.0f, 0.0f, 0.0f));
    frontWall1.drawColor(shader, frontWall1Model);
    
    // Back wall (facing +Z)
    mat4 backWall1Model = translate(model, vec3(0.0f, 2.5f, 5.0f));
    backWall1Model = rotate(backWall1Model, radians(90.0f), vec3(1.0f, 0.0f, 0.0f));
    backWall1.drawColor(shader, backWall1Model);
    
    // Left wall (facing +X)
    mat4 leftWall1Model = translate(model, vec3(-5.0f, 2.5f, 0.0f));
    leftWall1Model = rotate(leftWall1Model, radians(90.0f), vec3(0.0f, 1.0f, 0.0f));
    leftWall1Model = rotate(leftWall1Model, radians(90.0f), vec3(1.0f, 0.0f, 0.0f));
    leftWall1.drawColor(shader, leftWall1Model);
    
    // Right wall (facing +X)
    mat4 rightWall1Model = translate(model, vec3(5.0f, 2.5f, 0.0f));
    rightWall1Model = rotate(rightWall1Model, radians(-90.0f), vec3(0.0f, 1.0f, 0.0f));
    rightWall1Model = rotate(rightWall1Model, radians(90.0f), vec3(1.0f, 0.0f, 0.0f));
    rightWall1.drawColor(shader, rightWall1Model);
    
    // Door on front wall
    mat4 doorModel = translate(model, vec3(0.0f, 1.0f, -4.95f));
    doorModel = rotate(doorModel, radians(90.0f), vec3(0.0f, 0.0f, 1.0f));
    door1.draw(shader, doorModel);
    
    // Windows on right wall
    mat4 window1Model = translate(model, vec3(4.95f, 3.0f, -1.5f));
    window1Model = rotate(window1Model, radians(90.0f), vec3(0.0f, 0.0f, 1.0f));
    window1.draw(shader, window1Model);
    

    // Fan attached to ceiling at center
   // mat4 fanModel = translate(model, vec3(0.0f, 4.9f, 0.0f));
    //drawFan(shader, fanModel, fanRotationAngle);
}

void drawExerciseBike(Shader& shader, mat4 model, vec3 equipmentPosition, vec3 room_position) {
    mat4 exercise_bike_cube_11_model = translate(model, vec3(-0.8f, 0.15f, -1.4f));
    mat4 exercise_bike_cube_12_model = translate(model, vec3(+0.8f, 0.15f, -1.4f));
    mat4 exercise_bike_cube_13_model = translate(model, vec3(-0.8f, 0.15f, +1.4f));
    mat4 exercise_bike_cube_14_model = translate(model, vec3(+0.8f, 0.15f, +1.4f));

    mat4 exercise_bike_xbar_11_model = translate(model, vec3(+0.0f, 0.15f, -1.4f));
    mat4 exercise_bike_xbar_12_model = translate(model, vec3(+0.0f, 0.15f, +1.4f));

    mat4 exercise_bike_zbar_11_model = translate(model, vec3(+0.0f, 0.15f, +0.0f));

    mat4 exercise_bike_ybar_11_model = translate(model, vec3(-0.2f, 0.9f, -0.95f));
    exercise_bike_ybar_11_model = rotate(exercise_bike_ybar_11_model, radians(30.0f), vec3(1.0f, 0.0f, 0.0f));
    mat4 exercise_bike_ybar_12_model = translate(model, vec3(+0.2f, 0.9f, -0.95f));
    exercise_bike_ybar_12_model = rotate(exercise_bike_ybar_12_model, radians(30.0f), vec3(1.0f, 0.0f, 0.0f));

    mat4 exercise_bike_ybar_21_model = translate(model, vec3(0.0f, 0.9f, 0.36f));
    exercise_bike_ybar_21_model = rotate(exercise_bike_ybar_21_model, radians(-55.0f), vec3(1.0f, 0.0f, 0.0f));

    mat4 exercise_bike_ybar_31_model = translate(model, vec3(0.0f, 2.0f, -0.4f));
    exercise_bike_ybar_31_model = rotate(exercise_bike_ybar_31_model, radians(20.0f), vec3(1.0f, 0.0f, 0.0f));
    mat4 exercise_bike_ybar_32_model = translate(model, vec3(0.0f, 1.0f, 1.4f));
    exercise_bike_ybar_32_model = rotate(exercise_bike_ybar_32_model, radians(20.0f), vec3(1.0f, 0.0f, 0.0f));

    if (exerciseBikeOn) {
        exercise_bike_wheel_angle += 120.0f * deltaTime; // spin rate scaled by frame time
        if (exercise_bike_wheel_angle > 360.0f) exercise_bike_wheel_angle -= 360.0f;
    }

    mat4 exercise_bike_wheel_model = translate(model, vec3(0.0f, 0.8f, -0.6f));
    exercise_bike_wheel_model = rotate(exercise_bike_wheel_model, radians(-exercise_bike_wheel_angle), vec3(1.0f, 0.0f, 0.0f));
    exercise_bike_wheel_model = rotate(exercise_bike_wheel_model, radians(90.0f), vec3(0.0f, 0.0f, 1.0f));

    mat4 exercise_bike_seat_model = translate(model, vec3(0.0f, 1.68f, 1.64f));

    mat4 exercise_bike_xhandle_model = translate(model, vec3(0.0f, 2.4f, -0.2f));
    exercise_bike_xhandle_model = rotate(exercise_bike_xhandle_model, radians(90.0f), vec3(0.0f, 0.0f, 1.0f));

    mat4 exercise_bike_yhandle1_model = translate(model, vec3(-0.5f, 2.25f, -0.1f));
    exercise_bike_yhandle1_model = rotate(exercise_bike_yhandle1_model, radians(150.0f), vec3(1.0f, 0.0f, 0.0f));
    mat4 exercise_bike_yhandle2_model = translate(model, vec3(+0.5f, 2.25f, -0.1f));
    exercise_bike_yhandle2_model = rotate(exercise_bike_yhandle2_model, radians(150.0f), vec3(1.0f, 0.0f, 0.0f));

    mat4 exercise_bike_stadium_model = translate(model, vec3(0.15f, 0.8f, 0.2f));
    exercise_bike_stadium_model = rotate(exercise_bike_stadium_model, radians(90.0f), vec3(0.0f, 1.0f, 0.0f));

    mat4 exercise_bike_xpipe_model = translate(model, vec3(0.0f, 0.8f, 1.0f));
    exercise_bike_xpipe_model = rotate(exercise_bike_xpipe_model, radians(-exercise_bike_wheel_angle), vec3(1.0f, 0.0f, 0.0f));
    exercise_bike_xpipe_model = rotate(exercise_bike_xpipe_model, radians(90.0f), vec3(0.0f, 0.0f, 1.0f));

    mat4 exercise_bike_ypipe1_model = translate(model, vec3(0.25f, 1.05f, 1.0f));
    mat4 inverseTranslate = translate(mat4(1.0f), vec3(-0.25f, -0.80f, -1.0f) - equipmentPosition - room_position);
    mat4 pivotRotate = rotate(mat4(1.0f), radians(-exercise_bike_wheel_angle), vec3(1.0f, 0.0f, 0.0f));
    mat4 forwardTranslate = translate(mat4(1.0f), vec3(0.25f, 0.80f, 1.0f) + equipmentPosition + room_position);
    exercise_bike_ypipe1_model = forwardTranslate * pivotRotate * inverseTranslate * exercise_bike_ypipe1_model;

    mat4 exercise_bike_ypipe2_model = translate(model, vec3(-0.25f, 1.05f - 0.5f, 1.0f));
    inverseTranslate = translate(mat4(1.0f), vec3(-0.25f, -0.80f, -1.0f) - equipmentPosition - room_position);
    pivotRotate = rotate(mat4(1.0f), radians(-exercise_bike_wheel_angle - 360.0f), vec3(1.0f, 0.0f, 0.0f));
    forwardTranslate = translate(mat4(1.0f), vec3(0.25f, 0.80f, 1.0f) + equipmentPosition + room_position);
    exercise_bike_ypipe2_model = forwardTranslate * pivotRotate * inverseTranslate * exercise_bike_ypipe2_model;

    mat4 exercise_bike_padel1_model = translate(model, vec3(0.40f, 1.05f + 0.5f / 2.0f, 1.0f));
    inverseTranslate = translate(mat4(1.0f), vec3(-0.25f, -0.80f, -1.0f) - equipmentPosition - room_position);
    pivotRotate = rotate(mat4(1.0f), radians(-exercise_bike_wheel_angle), vec3(1.0f, 0.0f, 0.0f));
    forwardTranslate = translate(mat4(1.0f), vec3(0.25f, 0.80f, 1.0f) + equipmentPosition + room_position);
    exercise_bike_padel1_model = forwardTranslate * pivotRotate * inverseTranslate * exercise_bike_padel1_model;

    mat4 exercise_bike_padel2_model = translate(model, vec3(-0.40f, 0.55f - 0.5f / 2.0f, 1.0f));
    inverseTranslate = translate(mat4(1.0f), vec3(-0.25f, -0.80f, -1.0f) - equipmentPosition - room_position);
    pivotRotate = rotate(mat4(1.0f), radians(-exercise_bike_wheel_angle - 360.0f), vec3(1.0f, 0.0f, 0.0f));
    forwardTranslate = translate(mat4(1.0f), vec3(0.25f, 0.80f, 1.0f) + equipmentPosition + room_position);
    exercise_bike_padel2_model = forwardTranslate * pivotRotate * inverseTranslate * exercise_bike_padel2_model;

    // Draw all exercise bike components
    exercise_bike_cube_11.drawColor(shader, exercise_bike_cube_11_model);
    exercise_bike_cube_12.drawColor(shader, exercise_bike_cube_12_model);
    exercise_bike_cube_13.drawColor(shader, exercise_bike_cube_13_model);
    exercise_bike_cube_14.drawColor(shader, exercise_bike_cube_14_model);
    exercise_bike_xbar_11.drawColor(shader, exercise_bike_xbar_11_model);
    exercise_bike_xbar_12.drawColor(shader, exercise_bike_xbar_12_model);
    exercise_bike_zbar_11.drawColor(shader, exercise_bike_zbar_11_model);
    exercise_bike_ybar_11.drawColor(shader, exercise_bike_ybar_11_model);
    exercise_bike_ybar_12.drawColor(shader, exercise_bike_ybar_12_model);
    exercise_bike_ybar_21.drawColor(shader, exercise_bike_ybar_21_model);
    exercise_bike_ybar_31.drawColor(shader, exercise_bike_ybar_31_model);
    exercise_bike_ybar_32.drawColor(shader, exercise_bike_ybar_32_model);
    exercise_bike_wheel.drawColor(shader, exercise_bike_wheel_model);
    exercise_bike_seat.drawColor(shader, exercise_bike_seat_model);
    exercise_bike_xhandle.drawColor(shader, exercise_bike_xhandle_model);
    exercise_bike_yhandle1.drawColor(shader, exercise_bike_yhandle1_model);
    exercise_bike_yhandle2.drawColor(shader, exercise_bike_yhandle2_model);
    excrcise_bike_xpipe.drawColor(shader, exercise_bike_xpipe_model);
    exercise_bike_ypipe1.drawColor(shader, exercise_bike_ypipe1_model);
    exercise_bike_ypipe2.drawColor(shader, exercise_bike_ypipe2_model);
    exercise_bike_padel1.drawColor(shader, exercise_bike_padel1_model);
    exercise_bike_padel2.drawColor(shader, exercise_bike_padel2_model);
}
void drawTreadmill(Shader& shader, mat4 model) {
    mat4 treadmill_cube_11_model = translate(model, vec3(-0.5f, 0.06f, -0.7f));
    mat4 treadmill_cube_12_model = translate(model, vec3(+0.5f, 0.06f, -0.7f));
    mat4 treadmill_cube_13_model = translate(model, vec3(-0.5f, 0.06f, +0.7f));
    mat4 treadmill_cube_14_model = translate(model, vec3(+0.5f, 0.06f, +0.7f));

    // Side frame rails - rotated rectangles to simulate stadium shapes
    mat4 treadmill_zstadium1_model = translate(model, vec3(-0.5f, 0.14f, 0.0f));
    treadmill_zstadium1_model = rotate(treadmill_zstadium1_model, radians(90.0f), vec3(0.0f, 1.0f, 0.0f));
    
    mat4 treadmill_zstadium2_model = translate(model, vec3(+0.5f, 0.14f, 0.0f));
    treadmill_zstadium2_model = rotate(treadmill_zstadium2_model, radians(90.0f), vec3(0.0f, 1.0f, 0.0f));
    
    // Main running belt track surface (flat horizontal)
    mat4 treadmill_zstadium3_model = translate(model, vec3(0.0f, 0.18f, 0.0f));
    treadmill_zstadium3_model = rotate(treadmill_zstadium3_model, radians(90.0f), vec3(0.0f, 1.0f, 0.0f));
    
    // Control panel at front
    mat4 treadmill_zstadium4_model = translate(model, vec3(0.0f, 0.5f, -0.75f));

    // Rotating cylinders (rollers)
    mat4 treadmill_xcylinder1_model = translate(model, vec3(0.0f, 0.14f, -0.65f));
    treadmill_xcylinder1_model = rotate(treadmill_xcylinder1_model, radians(90.0f), vec3(0.0f, 0.0f, 1.0f));
    // Spin around X so roller axis matches belt direction
    treadmill_xcylinder1_model = rotate(treadmill_xcylinder1_model, radians(treadmill_belt_angle), vec3(0.0f, 1.0f, 0.0f));
    
    mat4 treadmill_xcylinder2_model = translate(model, vec3(0.0f, 0.14f, +0.65f));
    treadmill_xcylinder2_model = rotate(treadmill_xcylinder2_model, radians(90.0f), vec3(0.0f, 0.0f, 1.0f));
    // Spin around X so roller axis matches belt direction
    treadmill_xcylinder2_model = rotate(treadmill_xcylinder2_model, radians(treadmill_belt_angle), vec3(0.0f, 1.0f, 0.0f));

    // Handrails - vertical bars on sides
    mat4 treadmill_ybar1_model = translate(model, vec3(-0.5f, 0.8f, -0.65f));
    treadmill_ybar1_model = rotate(treadmill_ybar1_model, radians(8.0f), vec3(1.0f, 0.0f, 0.0f));
    treadmill_ybar1_model = rotate(treadmill_ybar1_model, radians(90.0f), vec3(0.0f, 1.0f, 0.0f));

    mat4 treadmill_ybar2_model = translate(model, vec3(+0.5f, 0.8f, -0.65f));
    treadmill_ybar2_model = rotate(treadmill_ybar2_model, radians(8.0f), vec3(1.0f, 0.0f, 0.0f));
    treadmill_ybar2_model = rotate(treadmill_ybar2_model, radians(90.0f), vec3(0.0f, 1.0f, 0.0f));

    // Handrail support bars
    mat4 treadmill_zbar1_model = translate(model, vec3(-0.5f, 1.3f, -0.45f));
    treadmill_zbar1_model = rotate(treadmill_zbar1_model, radians(90.0f), vec3(0.0f, 1.0f, 0.0f));
    treadmill_zbar1_model = rotate(treadmill_zbar1_model, radians(90.0f), vec3(0.0f, 0.0f, 1.0f));

    mat4 treadmill_zbar2_model = translate(model, vec3(+0.5f, 1.3f, -0.45f));
    treadmill_zbar2_model = rotate(treadmill_zbar2_model, radians(90.0f), vec3(0.0f, 1.0f, 0.0f));
    treadmill_zbar2_model = rotate(treadmill_zbar2_model, radians(90.0f), vec3(0.0f, 0.0f, 1.0f));

    // Display panel at top (face normal along +Y)
    mat4 treadmill_top_model = translate(model, vec3(0.0f, 1.0f, -0.75f));
    treadmill_top_model = rotate(treadmill_top_model, radians(90.0f), vec3(1.0f, 0.0f, 0.0f));

    // Update belt animation
    if (treadmillOn) {
        treadmill_belt_angle += 3.0f * deltaTime * 60.0f; // Smooth animation
        if (treadmill_belt_angle > 360.0f) treadmill_belt_angle -= 360.0f;
    }

    // RUNNING BELT - horizontal (normal along +Y)
    mat4 treadmill_belt_model = translate(model, vec3(0.0f, 0.2f, 0.0f));
    treadmill_belt_model = rotate(treadmill_belt_model, radians(90.0f), vec3(0.0f, 1.0f, 0.0f));
    
    // Draw all treadmill components
    treadmill_cube_11.drawColor(shader, treadmill_cube_11_model);
    treadmill_cube_12.drawColor(shader, treadmill_cube_12_model);
    treadmill_cube_13.drawColor(shader, treadmill_cube_13_model);
    treadmill_cube_14.drawColor(shader, treadmill_cube_14_model);

    treadmill_zstadium1.drawColor(shader, treadmill_zstadium1_model);
    treadmill_zstadium2.drawColor(shader, treadmill_zstadium2_model);
    treadmill_zstadium3.drawColor(shader, treadmill_zstadium3_model);
    treadmill_zstadium4.drawColor(shader, treadmill_zstadium4_model);

    treadmill_xcylinder1.drawColor(shader, treadmill_xcylinder1_model);
    treadmill_xcylinder2.drawColor(shader, treadmill_xcylinder2_model);

    treadmill_ybar1.drawColor(shader, treadmill_ybar1_model);
    treadmill_ybar2.drawColor(shader, treadmill_ybar2_model);

    treadmill_zbar1.drawColor(shader, treadmill_zbar1_model);
    treadmill_zbar2.drawColor(shader, treadmill_zbar2_model);

    treadmill_top.drawColor(shader, treadmill_top_model);
    
    // Draw the running belt on top
    // Enable belt UV scroll
    shader.setBool("useBeltScroll", true);
    shader.setFloat("beltScroll", treadmill_belt_angle * 2.9f);
    treadmill_belt.drawColor(shader, treadmill_belt_model);
    shader.setBool("useBeltScroll", false);
}

void drawStairClimber(Shader& shader, mat4 model, vec3 roomPos, vec3 equipmentPos, vec3 equipmentRot) {

    vec3 pivotPoint;
    mat4 reverseTranslate;
    mat4 rotatePivot;
    mat4 forwardTranslate;

    glm::vec3 current1 = stair_climber_path[stair_climber_idx1];
    float tx1 = current1.x - stair_climber_prev1.x, ty1 = current1.y - stair_climber_prev1.y, tz1 = current1.z - stair_climber_prev1.z;
    stair_climber_idx1 = (stair_climber_idx1 + 1) % stair_climber_path.size();

    glm::vec3 current2 = stair_climber_path[stair_climber_idx2];
    float tx2 = current2.x - stair_climber_prev2.x, ty2 = current2.y - stair_climber_prev2.y, tz2 = current2.z - stair_climber_prev2.z;
    stair_climber_idx2 = (stair_climber_idx2 + 1) % stair_climber_path.size();

    glm::vec3 current3 = stair_climber_path[stair_climber_idx3];
    float tx3 = current3.x - stair_climber_prev3.x, ty3 = current3.y - stair_climber_prev3.y, tz3 = current3.z - stair_climber_prev3.z;
    stair_climber_idx3 = (stair_climber_idx3 + 1) % stair_climber_path.size();

    glm::vec3 current4 = stair_climber_path[stair_climber_idx4];
    float tx4 = current4.x - stair_climber_prev4.x, ty4 = current4.y - stair_climber_prev4.y, tz4 = current4.z - stair_climber_prev4.z;
    stair_climber_idx4 = (stair_climber_idx4 + 1) % stair_climber_path.size();

    glm::vec3 current5 = stair_climber_path[stair_climber_idx5];
    float tx5 = current5.x - stair_climber_prev5.x, ty5 = current5.y - stair_climber_prev5.y, tz5 = current5.z - stair_climber_prev5.z;
    stair_climber_idx5 = (stair_climber_idx5 + 1) % stair_climber_path.size();

    glm::vec3 current6 = stair_climber_path[stair_climber_idx6];
    float tx6 = current6.x - stair_climber_prev6.x, ty6 = current6.y - stair_climber_prev6.y, tz6 = current6.z - stair_climber_prev6.z;
    stair_climber_idx6 = (stair_climber_idx6 + 1) % stair_climber_path.size();

    if (!stairClimberOn) {
        tx1 = 0.0f, ty1 = -1.0f, tz1 = 0.0f;
        tx2 = 0.0f, ty2 = -1.0f, tz2 = 0.0f;
        tx3 = 0.0f, ty3 = -1.0f, tz3 = 0.0f;
        tx4 = 0.0f, ty4 = -1.0f, tz4 = 0.0f;
        tx5 = 0.0f, ty5 = -1.0f, tz5 = 0.0f;
        tx6 = 0.0f, ty6 = -1.0f, tz6 = 0.0f;
    }

    mat4 stair_climber_stair1_model = translate(model, vec3(0.0f + tx1, 1.75f + ty1 + 1.0f, -0.25f + tz1));

    //stair_climber_stair1_model = forward_translate * rotate_y * reverse_translate * stair_climber_stair1_model;
    //stair_climber_stair1_model = _rotateAroundPivot(stair_climber_stair1_model, roomPos + equipmentPos + vec3(0.0f, 1.75f, -0.25f), equipmentRot);
    mat4 stair_climber_stair2_model = translate(model, vec3(0.0f + tx2, 1.25f + ty2 + 1.0f, +0.25f + tz2));
    //stair_climber_stair2_model = _rotateAroundPivot(stair_climber_stair2_model, roomPos + equipmentPos + vec3(0.0f, 1.25f, +0.25f), equipmentRot);
    mat4 stair_climber_stair3_model = translate(model, vec3(0.0f + tx3, 0.75f + ty3 + 1.0f, +0.75f + tz3));
    //stair_climber_stair3_model = _rotateAroundPivot(stair_climber_stair3_model, roomPos + equipmentPos + vec3(0.0f, 0.75f, +0.75f), equipmentRot);
    mat4 stair_climber_stair4_model = translate(model, vec3(0.0f + tx4, 0.25f + ty4 + 1.0f, +0.25f + tz4));
    //stair_climber_stair4_model = _rotateAroundPivot(stair_climber_stair4_model, roomPos + equipmentPos + vec3(0.0f, 0.25f, +0.25f), equipmentRot);
    mat4 stair_climber_stair5_model = translate(model, vec3(0.0f + tx5, 0.75f + ty5 + 1.0f, -0.25f + tz5));
    //stair_climber_stair5_model = _rotateAroundPivot(stair_climber_stair5_model, roomPos + equipmentPos + vec3(0.0f, 0.75f, -0.25f), equipmentRot);
    mat4 stair_climber_stair6_model = translate(model, vec3(0.0f + tx6, 1.25f + ty6 + 1.0f, -0.75f + tz6));
    //stair_climber_stair6_model = _rotateAroundPivot(stair_climber_stair6_model, roomPos + equipmentPos + vec3(0.0f, 1.25f, -0.75f), equipmentRot);

    mat4 stair_climber_left_st1_model = translate(model, vec3(-0.8f, 1.0f, 0.0f));
    stair_climber_left_st1_model = rotate(stair_climber_left_st1_model, radians(90.0f), vec3(0.0f, 1.0f, 0.0f));

    pivotPoint = roomPos + equipmentPos + vec3(-0.8f, 1.0f, 0.0f);
    reverseTranslate = translate(mat4(1.0f), -pivotPoint);
    rotatePivot = rotate(mat4(1.0f), radians(45.0f), vec3(1.0f, 0.0f, 0.0f));
    forwardTranslate = translate(mat4(1.0f), pivotPoint);
    stair_climber_left_st1_model = forwardTranslate * rotatePivot * reverseTranslate * stair_climber_left_st1_model;
    //stair_climber_left_st1_model = _rotateAroundPivot(stair_climber_left_st1_model, pivotPoint, equipmentRot, vec3(45.0f, 0.0f, 0.0f));

    mat4 stair_climber_right_st1_model = translate(model, vec3(0.8f, 1.0f, 0.0f));
    stair_climber_right_st1_model = rotate(stair_climber_right_st1_model, radians(90.0f), vec3(0.0f, 1.0f, 0.0f));
    pivotPoint = roomPos + equipmentPos + vec3(0.8f, 1.0f, 0.0f);
    reverseTranslate = translate(mat4(1.0f), -pivotPoint);
    rotatePivot = rotate(mat4(1.0f), radians(45.0f), vec3(1.0f, 0.0f, 0.0f));
    forwardTranslate = translate(mat4(1.0f), pivotPoint);
    stair_climber_right_st1_model = forwardTranslate * rotatePivot * reverseTranslate * stair_climber_right_st1_model;
    //stair_climber_right_st1_model = _rotateAroundPivot(stair_climber_right_st1_model, pivotPoint, equipmentRot);

    mat4 stair_climber_top_cu1_model = translate(model, vec3(0.0f, 2.05f, -0.75f));

    mat4 stair_climber_back_cu1_model = translate(model, vec3(0.0f, 1.05f, -1.1f));

    mat4 stair_climber_front_cu1_model = translate(model, vec3(0.0f, 0.2f, 0.8f));

    mat4 stair_climber_top_cy1_model = translate(model, vec3(0.0, 2.6f, -0.75f));

    mat4 stair_climber_top_cu11_model = translate(model, vec3(0.0f, 3.1f, -0.75f));
    pivotPoint = roomPos + equipmentPos + vec3(0.0f, 3.15f, -0.75f);
    reverseTranslate = translate(mat4(1.0f), -pivotPoint);
    rotatePivot = rotate(mat4(1.0f), radians(-30.0f), vec3(1.0f, 0.0f, 0.0f));
    forwardTranslate = translate(mat4(1.0f), pivotPoint);
    stair_climber_top_cu11_model = forwardTranslate * rotatePivot * reverseTranslate * stair_climber_top_cu11_model;

    mat4 stair_climber_left_cy1_model = translate(model, vec3(-0.8f, 2.25f, 0.25f));
    mat4 stair_climber_right_cy1_model = translate(model, vec3(+0.8f, 2.25f, 0.25f));

    mat4 stair_climber_left_cy2_model = translate(model, vec3(-0.8f, 2.95f, 0.425f));
    stair_climber_left_cy2_model = rotate(stair_climber_left_cy2_model, radians(90.0f), vec3(1.0f, 0.0f, 0.0f));
    pivotPoint = roomPos + equipmentPos + vec3(-0.8f, 2.95f, 0.225f);
    reverseTranslate = translate(mat4(1.0f), -pivotPoint);
    rotatePivot = rotate(mat4(1.0f), radians(20.0f), vec3(1.0f, 0.0f, 0.0f));
    forwardTranslate = translate(mat4(1.0f), pivotPoint);
    stair_climber_left_cy2_model = forwardTranslate * rotatePivot * reverseTranslate * stair_climber_left_cy2_model;

    mat4 stair_climber_right_cy2_model = translate(model, vec3(+0.8f, 2.95f, 0.425f));
    stair_climber_right_cy2_model = rotate(stair_climber_right_cy2_model, radians(90.0f), vec3(1.0f, 0.0f, 0.0f));
    pivotPoint = roomPos + equipmentPos + vec3(+0.8f, 2.95f, 0.225f);
    reverseTranslate = translate(mat4(1.0f), -pivotPoint);
    rotatePivot = rotate(mat4(1.0f), radians(20.0f), vec3(1.0f, 0.0f, 0.0f));
    forwardTranslate = translate(mat4(1.0f), pivotPoint);
    stair_climber_right_cy2_model = forwardTranslate * rotatePivot * reverseTranslate * stair_climber_right_cy2_model;

    // Draw all stair climber components
    stair_climber_stair1.drawColor(shader, stair_climber_stair1_model);
    stair_climber_stair2.drawColor(shader, stair_climber_stair2_model);
    stair_climber_stair3.drawColor(shader, stair_climber_stair3_model);
    stair_climber_stair4.drawColor(shader, stair_climber_stair4_model);
    stair_climber_stair5.drawColor(shader, stair_climber_stair5_model);
    stair_climber_stair6.drawColor(shader, stair_climber_stair6_model);
    stair_climber_top_cu1.drawColor(shader, stair_climber_top_cu1_model);
    stair_climber_back_cu1.drawColor(shader, stair_climber_back_cu1_model);
    stair_climber_front_cu1.drawColor(shader, stair_climber_front_cu1_model);
    stair_climber_top_cy1.drawColor(shader, stair_climber_top_cy1_model);
    stair_climber_top_cu11.drawColor(shader, stair_climber_top_cu11_model);
    stair_climber_left_cy1.drawColor(shader, stair_climber_left_cy1_model);
    stair_climber_right_cy1.drawColor(shader, stair_climber_right_cy1_model);
    stair_climber_left_cy2.drawColor(shader, stair_climber_left_cy2_model);
    stair_climber_right_cy2.drawColor(shader, stair_climber_right_cy2_model);

}
mat4 _rotateAroundPivot(mat4 model, vec3 pivot, vec3 angle) {
    mat4 reverse_translate = translate(mat4(1.0f), -pivot);
    mat4 rotate_x = rotate(mat4(1.0f), radians(angle[0]), vec3(1.0f, 0.0f, 0.0f));
    mat4 rotate_y = rotate(mat4(1.0f), radians(angle[1]), vec3(0.0f, 1.0f, 0.0f));
    mat4 rotate_z = rotate(mat4(1.0f), radians(angle[2]), vec3(0.0f, 0.0f, 1.0f));
    mat4 forward_translate = translate(mat4(1.0f), +pivot);

    model = forward_translate * 
        rotate_z * rotate_y * rotate_x * 
        reverse_translate * model;

    return model;
}

void drawElipticalMachine(Shader& shader, mat4 model, vec3 room_position, vec3 equipment_position, vec3 equipment_rotation) {
    vec3 current_position = elliptical_path[eliptical_machine1_idx];
    vec3 _translation = eliptical_machine1_initial_position - current_position;
    vec3 _translation2 = eliptical_machine1_initial_position2 - elliptical_path[(eliptical_machine1_idx + 180) % elliptical_path.size()];

    if (!ellipticalMachineOn) {
        eliptical_machine1_idx = 0;
    }

    if (eliptical_machine1_idx == 0) eliptical_machine1_angle = 0.0f;
    if (eliptical_machine1_idx >= 0 && eliptical_machine1_idx < 90) eliptical_machine1_angle = eliptical_machine1_angle - 1.0f / 8.0f;
    else if (eliptical_machine1_idx >= 90 && eliptical_machine1_idx < 180) eliptical_machine1_angle = eliptical_machine1_angle + 1.0f / 8.0f;
    else if (eliptical_machine1_idx > 180 && eliptical_machine1_idx < 270) eliptical_machine1_angle = eliptical_machine1_angle + 1.0f / 8.0f;
    else if (eliptical_machine1_idx >= 270 && eliptical_machine1_idx < 360) eliptical_machine1_angle = eliptical_machine1_angle - 1.0f / 8.0f;

    if (eliptical_machine1_idx == 0) eliptical_machine1_angle3 = 0.0f * 1.0f / 8.0f;
    if (eliptical_machine1_idx >= 0 && eliptical_machine1_idx < 90) eliptical_machine1_angle3 = eliptical_machine1_angle3 + 1.0f / 8.0f;
    else if (eliptical_machine1_idx >= 90 && eliptical_machine1_idx < 180) eliptical_machine1_angle3 = eliptical_machine1_angle3 - 1.0f / 8.0f;
    else if (eliptical_machine1_idx > 180 && eliptical_machine1_idx < 270) eliptical_machine1_angle3 = eliptical_machine1_angle3 - 1.0f / 8.0f;
    else if (eliptical_machine1_idx >= 270 && eliptical_machine1_idx < 360) eliptical_machine1_angle3 = eliptical_machine1_angle3 + 1.0f / 8.0f;

    if (eliptical_machine1_idx == 0) eliptical_machine1_angle2 = 90.0f * 1.0f / 5.0f;
    if (eliptical_machine1_idx >= 0 && eliptical_machine1_idx < 90) eliptical_machine1_angle2 = eliptical_machine1_angle2 - 1.0f / 5.0f;
    else if (eliptical_machine1_idx >= 90 && eliptical_machine1_idx < 180) eliptical_machine1_angle2 = eliptical_machine1_angle2 - 1.0f / 5.0f;
    else if (eliptical_machine1_idx > 180 && eliptical_machine1_idx < 270) eliptical_machine1_angle2 = eliptical_machine1_angle2 + 1.0f / 5.0f;
    else if (eliptical_machine1_idx >= 270 && eliptical_machine1_idx < 360) eliptical_machine1_angle2 = eliptical_machine1_angle2 + 1.0f / 5.0f;

    mat4 eliptical_machine_left_zbar1_model = translate(model, _translation + vec3(0.2f, 0.0f, 0.0f));
    eliptical_machine_left_zbar1_model = rotate(eliptical_machine_left_zbar1_model, radians(eliptical_machine1_angle), vec3(1.0f, 0.0f, 0.0f));

    mat4 eliptical_machine_right_zbar1_model = translate(model, _translation2 + vec3(-0.2f, 0.0f, 0.0f));
    eliptical_machine_right_zbar1_model = rotate(eliptical_machine_right_zbar1_model, radians(eliptical_machine1_angle3), vec3(1.0f, 0.0f, 0.0f));

    mat4 eliptical_machine_left_cy1_model = translate(model, vec3(-0.05f, 0.0f, 0.55f) + vec3(0.2f, 0.0f, 0.0f));
    eliptical_machine_left_cy1_model = rotate(eliptical_machine_left_cy1_model, radians(1.0f * eliptical_machine1_idx), vec3(1.0f, 0.0f, 0.0f));
    eliptical_machine_left_cy1_model = rotate(eliptical_machine_left_cy1_model, radians(90.0f), vec3(0.0f, 0.0f, 1.0f));

    mat4 eliptical_machine_right_cy1_model = translate(model, vec3(-0.05f, 0.0f, 0.55f) + vec3(-0.1f, 0.0f, 0.0f));
    eliptical_machine_right_cy1_model = rotate(eliptical_machine_right_cy1_model, radians(1.0f * eliptical_machine1_idx), vec3(1.0f, 0.0f, 0.0f));
    eliptical_machine_right_cy1_model = rotate(eliptical_machine_right_cy1_model, radians(90.0f), vec3(0.0f, 0.0f, 1.0f));

    mat4 eliptical_machine_left_ybar1_model = translate(model, vec3(0.0f, 0.45f, -0.5f) + vec3(0.2f, 0.0f, 0.0f));
    eliptical_machine_left_ybar1_model = rotate(eliptical_machine_left_ybar1_model, radians(eliptical_machine1_angle2), vec3(1.0f, 0.0f, 0.0f));

    mat4 eliptical_machine_right_ybar1_model = translate(model, vec3(0.0f, 0.45f, -0.5f) + vec3(-0.2f, 0.0f, 0.0f));
    eliptical_machine_right_ybar1_model = rotate(eliptical_machine_right_ybar1_model, radians(-eliptical_machine1_angle2), vec3(1.0f, 0.0f, 0.0f));

    mat4 eliptical_machine_mid_cyz1_model = translate(model, vec3(0.0f, -0.25f, 0.0f));
    eliptical_machine_mid_cyz1_model = rotate(eliptical_machine_mid_cyz1_model, radians(90.0f), vec3(1.0f, 0.0f, 0.0f));

    mat4 eliptical_machine_mid_cyy1_model = translate(model, vec3(0.0f, 0.25f, -0.5f));
    mat4 eliptical_machine_mid_cyy2_model = translate(model, vec3(0.0f, -0.125f, 0.55f));

    mat4 eliptical_machine_mid_cyx1_model = translate(model, vec3(0.0f, -0.25f, -0.6f));
    eliptical_machine_mid_cyx1_model = rotate(eliptical_machine_mid_cyx1_model, radians(90.0f), vec3(0.0f, 0.0f, 1.0f));

    mat4 eliptical_machine_mid_cyx2_model = translate(model, vec3(0.0f, -0.25f, 0.6f));
    eliptical_machine_mid_cyx2_model = rotate(eliptical_machine_mid_cyx2_model, radians(90.0f), vec3(0.0f, 0.0f, 1.0f));

    mat4 eliptical_machine_mid_cyx3_model = translate(model, vec3(0.0f, 0.0f, 0.55f));
    eliptical_machine_mid_cyx3_model = rotate(eliptical_machine_mid_cyx3_model, radians(90.0f), vec3(0.0f, 0.0f, 1.0f));

    mat4 eliptical_machine_mid_cyx4_model = translate(model, vec3(0.0f, 0.45f, -0.5f));
    eliptical_machine_mid_cyx4_model = rotate(eliptical_machine_mid_cyx4_model, radians(90.0f), vec3(0.0f, 0.0f, 1.0f));

    mat4 eliptical_machine_left_xbar1_model = translate(model, _translation + vec3(0.2f, 0.0f, 0.0f));
    eliptical_machine_left_xbar1_model = rotate(eliptical_machine_left_xbar1_model, radians(eliptical_machine1_angle), vec3(1.0f, 0.0f, 0.0f));

    mat4 eliptical_machine_right_xbar1_model = translate(model, _translation2 + vec3(-0.2f, 0.0f, 0.0f));
    eliptical_machine_right_xbar1_model = rotate(eliptical_machine_right_xbar1_model, radians(eliptical_machine1_angle3), vec3(1.0f, 0.0f, 0.0f));

    mat4 eliptical_machine_mid_board_model = translate(model, vec3(0.0f, 0.76f, -0.5f));
    eliptical_machine_mid_board_model = rotate(eliptical_machine_mid_board_model, radians(45.0f), vec3(1.0f, 0.0f, 0.0f));
    // Minimal draw pass for visible elliptical machine
    eliptical_machine_left_zbar1.drawColor(shader, eliptical_machine_left_zbar1_model);
    eliptical_machine_right_zbar1.drawColor(shader, eliptical_machine_right_zbar1_model);
    eliptical_machine_left_ybar1.drawColor(shader, eliptical_machine_left_ybar1_model);
    eliptical_machine_right_ybar1.drawColor(shader, eliptical_machine_right_ybar1_model);
    eliptical_machine_mid_cyz1.drawColor(shader, eliptical_machine_mid_cyz1_model);
    eliptical_machine_mid_cyy1.drawColor(shader, eliptical_machine_mid_cyy1_model);
    eliptical_machine_mid_cyy2.drawColor(shader, eliptical_machine_mid_cyy2_model);
    eliptical_machine_mid_cyx1.drawColor(shader, eliptical_machine_mid_cyx1_model);
    eliptical_machine_mid_cyx2.drawColor(shader, eliptical_machine_mid_cyx2_model);
    eliptical_machine_mid_cyx3.drawColor(shader, eliptical_machine_mid_cyx3_model);
    eliptical_machine_mid_cyx4.drawColor(shader, eliptical_machine_mid_cyx4_model);
    eliptical_machine_left_xbar1.drawColor(shader, eliptical_machine_left_xbar1_model);
    eliptical_machine_right_xbar1.drawColor(shader, eliptical_machine_right_xbar1_model);
    eliptical_machine_mid_board.drawColor(shader, eliptical_machine_mid_board_model);

    eliptical_machine1_idx = (eliptical_machine1_idx + 1) % elliptical_path.size();
}

// Draw a rotating ceiling fan
/*void drawFan(Shader& shader, mat4 model, float rotationAngle) {
    mat4 rodModel = translate(model, vec3(0.0f, -0.1f, 0.0f));
    rodModel = scale(rodModel, vec3(0.08f, 0.05f, 0.08f));
    tubelight_room_1.drawColor(shader, rodModel);

    mat4 fanCenterModel = translate(model, vec3(0.0f, -0.16f, 0.0f));
    fanCenterModel = rotate(fanCenterModel, radians(90.0f), vec3(1.0f, 0.0f, 0.0f));
    fanCenterModel = scale(fanCenterModel, vec3(0.15f, 0.15f, 0.1f));
    tubelight_room_1.drawColor(shader, fanCenterModel);

    // Rotate blade assembly
    mat4 fanBladeModel = translate(model, vec3(0.0f, -0.2f, 0.0f));
    fanBladeModel = rotate(fanBladeModel, radians(rotationAngle), vec3(0.0f, 1.0f, 0.0f));

    mat4 blade1 = fanBladeModel;
    blade1 = scale(blade1, vec3(1.0f, 0.025f, 0.3f));
    fan_blade.drawColor(shader, blade1);

    mat4 blade2 = fanBladeModel;
    blade2 = rotate(blade2, radians(90.0f), vec3(0.0f, 1.0f, 0.0f));
    blade2 = scale(blade2, vec3(1.0f, 0.025f, 0.3f));
    fan_blade.drawColor(shader, blade2);

    mat4 blade3 = fanBladeModel;
    blade3 = rotate(blade3, radians(180.0f), vec3(0.0f, 1.0f, 0.0f));
    blade3 = scale(blade3, vec3(1.0f, 0.025f, 0.3f));
    fan_blade.drawColor(shader, blade3);

    mat4 blade4 = fanBladeModel;
    blade4 = rotate(blade4, radians(270.0f), vec3(0.0f, 1.0f, 0.0f));
    blade4 = scale(blade4, vec3(1.0f, 0.025f, 0.3f));
    fan_blade.drawColor(shader, blade4);
}*/

// Draw a rotating fan
// void drawFan(Shader& shader, mat4 model, float rotationAngle) {
//     // Support rod from ceiling (vertical cylinder along Y-axis)
//     mat4 rodModel = translate(model, vec3(0.0f, -0.1f, 0.0f));
//     rodModel = scale(rodModel, vec3(0.08f, 0.05f, 0.08f));
//     tubelight_room_1.drawColor(shader, rodModel);
//     
//     // Fan motor/center hub at bottom of rod
//     mat4 fanCenterModel = translate(model, vec3(0.0f, -0.16f, 0.0f));
//     fanCenterModel = rotate(fanCenterModel, radians(90.0f), vec3(1.0f, 0.0f, 0.0f));
//     fanCenterModel = scale(fanCenterModel, vec3(0.15f, 0.15f, 0.1f));
//     tubelight_room_1.drawColor(shader, fanCenterModel);
//     
//     // Rotating blades - smaller size
//     mat4 fanBladeModel = translate(model, vec3(0.0f, -0.2f, 0.0f));
//     fanBladeModel = rotate(fanBladeModel, radians(rotationAngle), vec3(0.0f, 1.0f, 0.0f));
//     
//     // Blade 1 (along X-axis) - smaller size
//     mat4 blade1 = fanBladeModel;
//     blade1 = scale(blade1, vec3(1.0f, 0.025f, 0.3f));
//     fan_blade.drawColor(shader, blade1);
//     
//     // Blade 2 (rotated 90 degrees)
//     mat4 blade2 = fanBladeModel;
//     blade2 = rotate(blade2, radians(90.0f), vec3(0.0f, 1.0f, 0.0f));
//     blade2 = scale(blade2, vec3(1.0f, 0.025f, 0.3f));
//     fan_blade.drawColor(shader, blade2);
// }

// Setup lighting for the shader
void setupLighting(Shader& shader) {
    // Directional Light
    shader.setVec3("dirLight.direction", vec3(-0.2f, -1.0f, -0.3f));
    shader.setVec3("dirLight.ambient", vec3(0.3f, 0.3f, 0.3f));
    shader.setVec3("dirLight.diffuse", vec3(0.8f, 0.8f, 0.8f));
    shader.setVec3("dirLight.specular", vec3(1.0f, 1.0f, 1.0f));
    
    // Point Lights (4 lights positioned around the room)
    vec3 pointLightPositions[] = {
        vec3(-3.0f, 4.0f, -3.0f),
        vec3( 3.0f, 4.0f, -3.0f),
        vec3(-3.0f, 4.0f,  3.0f),
        vec3( 3.0f, 4.0f,  3.0f)
    };
    
    shader.setInt("numPointLights", 4);
    for(int i = 0; i < 4; i++) {
        string number = to_string(i);
        shader.setVec3("pointLights[" + number + "].position", pointLightPositions[i]);
        shader.setVec3("pointLights[" + number + "].ambient", vec3(0.2f, 0.2f, 0.2f));
        shader.setVec3("pointLights[" + number + "].diffuse", vec3(0.5f, 0.5f, 0.5f));
        shader.setVec3("pointLights[" + number + "].specular", vec3(1.0f, 1.0f, 1.0f));
        shader.setFloat("pointLights[" + number + "].constant", 1.0f);
        shader.setFloat("pointLights[" + number + "].linear", 0.09f);
        shader.setFloat("pointLights[" + number + "].quadratic", 0.032f);
    }
    
    // Spot Light (from camera position)
    shader.setVec3("spotLight.position", basicCamera.eye);
    shader.setVec3("spotLight.direction", basicCamera.direction);
    shader.setFloat("spotLight.cutOff", cos(radians(12.5f)));
    shader.setVec3("spotLight.ambient", vec3(0.1f, 0.1f, 0.1f));
    shader.setVec3("spotLight.diffuse", vec3(1.0f, 1.0f, 1.0f));
    shader.setVec3("spotLight.specular", vec3(1.0f, 1.0f, 1.0f));
    shader.setFloat("spotLight.constant", 1.0f);
    shader.setFloat("spotLight.linear", 0.09f);
    shader.setFloat("spotLight.quadratic", 0.032f);
}

// Render the entire scene
void renderScene(Shader& shader, mat4 projection, mat4 view) {
    glm::mat4 model = glm::mat4(1.0f);
    
    // Room 1
    mat4 room1Model = translate(model, vec3(-5.0f, 0.0f, -5.0f));
    drawRoom(shader, room1Model, fanRotationAngle);

    vec3 bikePos = vec3(-2.5f, 0.0f, -2.5f);
    mat4 bikeModel = translate(room1Model, bikePos);
    drawExerciseBike(shader, bikeModel, bikePos, vec3(-5.0f, 0.0f, -5.0f));

    vec3 treadmillPos = vec3(+2.5f, 0.0f, -2.5f);
    mat4 treadmillModel = translate(room1Model, treadmillPos);
    drawTreadmill(shader, treadmillModel);

    vec3 stairPos = vec3(-2.5f, 0.0f, +2.5f);
    mat4 stairModel = translate(room1Model, stairPos);
    drawStairClimber(shader, stairModel, vec3(-5.0f, 0.0f, -5.0f), stairPos, vec3(0.0f, 0.0f, 0.0f));

    vec3 ellipticalPos = vec3(+2.5f, 0.7f, +2.5f);
    vec3 ellipticalRot = vec3(0.0f, 0.0f, 0.0f);
    mat4 ellipticalModel = translate(room1Model, ellipticalPos);
    ellipticalModel = scale(ellipticalModel, vec3(2.5f, 2.5f, 2.5f));
    drawElipticalMachine(shader, ellipticalModel, vec3(-5.0f, 0.0f, -5.0f), ellipticalPos, ellipticalRot);
}