#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "shader.h"
#include "basic_camera.h"

#include "Rectangle.h"
#include "Cube.h"
#include "Cylinder.h"
#include "Sphere.h"


#include <iostream>
#include <cmath>
#include <unistd.h>

using namespace std;
using namespace glm;

extern vector <float> cntrlPoints;
extern vector <float> vertices;

extern vector <float> coordinates;

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
void processInput(GLFWwindow* window);
void checkLighting(Shader& shader);
void applyViewportLightingState(int viewportIndex);

struct ViewportState {
    bool ambientOn;
    bool diffuseOn;
    bool specularOn;
    bool dirLightOn;
    bool pointLightOn;
    bool spotLightOn;
};

void drawRoom(Shader& shader, mat4 model, bool leftWall, bool rightWall);
void drawExerciseBike(Shader& shader, mat4 model, vec3 equipmentPosition, vec3 roomPos);
void drawStairClimber(Shader& shader, mat4 model, vec3 roomPos, 
    vec3 equipmentPos = vec3(0.0f, 0.0f, 0.0f),
    vec3 equipmentRot = vec3(0.0f, 0.0f, 0.0f));

void drawElipticalMachine(Shader& shader, mat4 model, vec3 room_position, vec3 equipment_position, vec3 equipment_rotation);
mat4 _rotateAroundPivot(mat4 model, vec3 pivot, vec3 angle);

void printControls() {
    cout << "===================================================\n";
    cout << "         GYMNASIUM LIGHTING SIMULATION            \n";
    cout << "===================================================\n";

    cout << " [ GLOBAL SCENE ]\n";
    cout << "  ESC        : Exit Program\n";
    cout << "  8          : Cycle Active Viewport (Red Border)\n";

    cout << "\n [ CAMERA MOVEMENT ]\n";
    cout << "  W / S      : Move Forward / Backward\n";
    cout << "  A / D      : Move Left / Right\n";
    cout << "  Q / E      : Yaw Left / Right\n";
    cout << "  R / F      : Pitch Up / Down\n";
    cout << "  Z / C      : Roll Left / Right\n";

    cout << "\n [ PRESET VIEWS ]\n";
    cout << "  UP Arrow   : Isometric View (Orthographic)\n";
    cout << "  DOWN Arrow : Top View (Orthographic)\n";
    cout << "  LEFT Arrow : Front View (Orthographic)\n";
    cout << "  RIGHT Arrow: Inside View (Perspective)\n";
    cout << "  M          : Side View (Orthographic)\n";
    cout << "  N          : Default Perspective View\n";

    cout << "\n [ EQUIPMENT ANIMATION ]\n";
    cout << "  4          : Toggle Exercise Bike\n";
    cout << "  9          : Toggle Stair Climber\n";
    cout << "  0          : Toggle Elliptical Machine\n";

    cout << "\n [ LIGHTING (Affects Active Viewport Only) ]\n";
    cout << "  1          : Toggle Directional Light\n";
    cout << "  2          : Toggle Point Lights (10 lights)\n";
    cout << "  3          : Toggle Spot Lights (5 lights)\n";
    cout << "  5          : Toggle Ambient Component\n";
    cout << "  6          : Toggle Diffuse Component\n";
    cout << "  7          : Toggle Specular Component\n";

    cout << "\n [ VIEWPORT MODES (All show same view, different lighting) ]\n";
    cout << "  Viewport 0 : Top-Left (Combined - All Lights)\n";
    cout << "  Viewport 1 : Top-Right (Ambient Only)\n";
    cout << "  Viewport 2 : Bottom-Left (Diffuse Only)\n";
    cout << "  Viewport 3 : Bottom-Right (Specular Only)\n";

    cout << "===================================================\n";
}

void renderScene(Shader& shader, glm::mat4 model, BasicCamera& cam, glm::mat4 projection) {
    shader.use();
    shader.setMat4("view", cam.createViewMatrix());
    shader.setMat4("projection", projection);
    shader.setVec3("viewPos", cam.eye);
    shader.setVec3("dirLight.direction", 0.0f, -1.0f, 0.0f);
    
    checkLighting(shader);
    
    // Point Lights
    shader.setVec3("pointLights[0].position", -5.0f, 0.0f, -5.0f - 1.0f);
    shader.setVec3("pointLights[1].position", -5.0f, 0.0f, -5.0f + 1.0f);
    shader.setVec3("pointLights[2].position", +5.0f, 0.0f, -5.0f - 1.0f);
    shader.setVec3("pointLights[3].position", +5.0f, 0.0f, -5.0f + 1.0f);
    shader.setVec3("pointLights[4].position", -5.0f, 6.0f, 5.0f - 1.0f);
    shader.setVec3("pointLights[5].position", -5.0f, 6.0f, 5.0f + 1.0f);
    shader.setVec3("pointLights[6].position", -5.0f, 0.0f, +5.0f - 1.0f);
    shader.setVec3("pointLights[7].position", -5.0f, 0.0f, +5.0f + 1.0f);
    shader.setVec3("pointLights[8].position", +20.0f, 0.0f, 0.0f - 1.0f);
    shader.setVec3("pointLights[9].position", +20.0f, 0.0f, 0.0f + 1.0f);
    for (int i = 0; i < 10; i++) {
        shader.setFloat("pointLights[" + to_string(i) + "].constant", 1.0f);
        shader.setFloat("pointLights[" + to_string(i) + "].linear", 0.09f);
        shader.setFloat("pointLights[" + to_string(i) + "].quadratic", 0.032f);
    }
    
    // Spot Lights
    shader.setVec3("spotLights[0].position", -5.0f, 4.9f, -5.0f);
    shader.setVec3("spotLights[1].position", +5.0f, 4.9f, -5.0f);
    shader.setVec3("spotLights[2].position", -5.0f, 4.9f, +5.0f);
    shader.setVec3("spotLights[3].position", +5.0f, 4.9f, +5.0f);
    shader.setVec3("spotLights[4].position", +20.0f, 9.9f, 0.0f);
    for (int i = 0; i < 5; i++) {
        shader.setVec3("spotLights[" + to_string(i) + "].direction", 0.0f, -1.0f, 0.0f);
        shader.setFloat("spotLights[" + to_string(i) + "].constant", 1.0f);
        shader.setFloat("spotLights[" + to_string(i) + "].linear", 0.09f);
        shader.setFloat("spotLights[" + to_string(i) + "].quadratic", 0.032f);
        shader.setFloat("spotLights[" + to_string(i) + "].cutOff", glm::cos(glm::radians(15.0f)));
    }
    
    // Room 1
    mat4 room1Model = translate(model, vec3(-5.0f, 0.0f, -5.0f));
    drawRoom(shader, room1Model, false, true);
    
    // Front Side (z = +3.0)
    // Exercise Bike 1 - Front Left
    mat4 bike1Model = translate(room1Model, vec3(-3.75f, 0.05f, +3.0f));
    drawExerciseBike(shader, bike1Model, vec3(-3.75f, 0.0f, +3.0f), vec3(-5.0f, 0.0f, -5.0f));

    // Stair Climber 1 - Front Center
    vec3 stair_climber1_pos = vec3(+1.25f, 0.3f, +3.0f);
    mat4 draw_stair_climber1_model = translate(room1Model, stair_climber1_pos);
    drawStairClimber(shader, draw_stair_climber1_model, vec3(-5.0f, 0.0f, -5.0f), stair_climber1_pos);
    
    // Elliptical Machine 1 - Front Right
    vec3 eliptical_machine1_position = vec3(+3.75f, 0.7f, +3.0f);
    vec3 eliptical_machine1_rotation = vec3(0.0f, 0.0f, 0.0f);
    mat4 eliptical_machine1_model = translate(room1Model, eliptical_machine1_position);
    eliptical_machine1_model = scale(eliptical_machine1_model, vec3(2.5f, 2.5f, 2.5f));
    drawElipticalMachine(shader, eliptical_machine1_model, vec3(-5.0f, 0.0f, -5.0f), eliptical_machine1_position, eliptical_machine1_rotation);

    // Back Side (z = -3.0)
    // Exercise Bike 2 - Back Left
    mat4 bike2Model = translate(room1Model, vec3(-3.75f, 0.05f, -3.0f));
    drawExerciseBike(shader, bike2Model, vec3(-3.75f, 0.0f, -3.0f), vec3(-5.0f, 0.0f, -5.0f));

    // Stair Climber 2 - Back Center
    vec3 stair_climber2_pos = vec3(+1.25f, 0.3f, -3.0f);
    mat4 draw_stair_climber2_model = translate(room1Model, stair_climber2_pos);
    drawStairClimber(shader, draw_stair_climber2_model, vec3(-5.0f, 0.0f, -5.0f), stair_climber2_pos);
    
    // Elliptical Machine 2 - Back Right
    vec3 eliptical_machine2_position = vec3(+3.75f, 0.7f, -3.0f);
    vec3 eliptical_machine2_rotation = vec3(0.0f, 0.0f, 0.0f);
    mat4 eliptical_machine2_model = translate(room1Model, eliptical_machine2_position);
    eliptical_machine2_model = scale(eliptical_machine2_model, vec3(2.5f, 2.5f, 2.5f));
    drawElipticalMachine(shader, eliptical_machine2_model, vec3(-5.0f, 0.0f, -5.0f), eliptical_machine2_position, eliptical_machine2_rotation);
}

void drawElipticalMachine(Shader& shader, mat4 model, vec3 room_position, vec3 equipment_position, vec3 equipment_rotation);
mat4 _rotateAroundPivot(mat4 model, vec3 pivot, vec3 angle);



glm::mat4 customRotate(glm::mat4 mat, float angle, glm::vec3 axis) {
    float radians = glm::radians(angle);
    float c = cos(radians);
    float s = sin(radians);
    float omc = 1.0f - c;

    axis = glm::normalize(axis);
    float x = axis.x;
    float y = axis.y;
    float z = axis.z;

    
    glm::mat4 rotMat(
        c + x*x*omc,     x*y*omc - z*s, x*z*omc + y*s, 0.0f,
        y*x*omc + z*s,   c + y*y*omc,   y*z*omc - x*s, 0.0f,
        z*x*omc - y*s,   z*y*omc + x*s, c + z*z*omc,   0.0f,
        0.0f,            0.0f,           0.0f,          1.0f
    );

    
    return mat * rotMat;
}


glm::mat4 manualPerspective(float fov, float aspect, float near, float far) {
    glm::mat4 result(0.0f);

    float tanHalfFovy = tan(fov / 2.0f);

    result[0][0] = 1.0f / (aspect * tanHalfFovy);
    result[1][1] = 1.0f / tanHalfFovy;
    result[2][2] = -(far + near) / (far - near);
    result[2][3] = -1.0f;
    result[3][2] = -(2.0f * far * near) / (far - near);

    return result;
}

glm::mat4 manualPerspective6(float fov, float aspect, float near, float far) {
    float tanHalfFov = tan(fov / 2.0f);

    float top = near * tanHalfFov;
    float bottom = -top;
    float right = top * aspect;
    float left = -right;

    glm::mat4 result(0.0f);

    result[0][0] = 2.0f * near / (right - left);
    result[1][0] = 0.0f;
    result[2][0] = (right + left) / (right - left);
    result[3][0] = 0.0f;

    result[0][1] = 0.0f;
    result[1][1] = 2.0f * near / (top - bottom);
    result[2][1] = (top + bottom) / (top - bottom);
    result[3][1] = 0.0f;

    result[0][2] = 0.0f;
    result[1][2] = 0.0f;
    result[2][2] = -(far + near) / (far - near);
    result[3][2] = -(2.0f * far * near) / (far - near);

    result[0][3] = 0.0f;
    result[1][3] = 0.0f;
    result[2][3] = -1.0f;
    result[3][3] = 0.0f;

    return result;
}

void processInput(GLFWwindow* window);

unsigned int SCR_WIDTH = 1920;
unsigned int SCR_HEIGHT = 1080;

BasicCamera camera(5.0f, 3.0f, 4.0f, 0.0f, 0.0f, 0.0f, glm::vec3(0.0f, 1.0f, 0.0f));
float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;

float deltaTime = 0.0f;
float lastFrame = 0.0f;

vec3 lightPosition = vec3(2.0f, 2.0f, 2.0f);

bool dirLightOn = true;
vector<bool> pointLightOn = { true, true, true, true, true };
vector<bool> spotLightOn = { true, true, true, true, true };

bool ambientLightOn = true, diffuseLightOn = true, specularLightOn = true;

ViewportState viewports[4] = {
    {true, true, true, true, true, true},
    {true, false, false, true, true, false},
    {false, true, false, true, true, false},
    {false, false, true, true, true, false}
};
int activeViewportID = 0;
bool key8Pressed = false;

bool _phong_color = true;

// Viewport mode variables
int viewportMode = 0; // 0: combined, 1: ambient only, 2: diffuse only, 3: directional only, 4: isometric, 5: front, 6: top, 7: inside
bool helpPrinted = false;

bool exerciseBikeOn = false;
bool treadmillOn = false;
bool stairClimberOn = false;
bool ellipticalMachineOn = false;

bool isPerspective = true;

// Room - Start
Rectangle floor1;
Rectangle roof1;
Rectangle leftWall1;
Rectangle rightWall1;
Rectangle frontWall1;
Rectangle backWall1;

Rectangle rightWall11;
Rectangle rightWall12;
Rectangle rightWall13;

Rectangle leftWall11;
Rectangle leftWall12;
Rectangle leftWall13;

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

// Stair Climber - Start

Cube stair_climber_stair1;
Cube stair_climber_stair2;
Cube stair_climber_stair3;
Cube stair_climber_stair4;
Cube stair_climber_stair5;
Cube stair_climber_stair6;

Cylinder stair_climber_left_st1;
Cylinder stair_climber_right_st1;

Cube stair_climber_top_cu1;
Cube stair_climber_back_cu1;
Cube stair_climber_front_cu1;

Cylinder stair_climber_top_cy1;

Cube stair_climber_top_cu11;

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



vec3 pivotPoint;
mat4 reverseTranslate;
mat4 reverseRotateBase;
mat4 rotatePivot;
mat4 forwardRotateBase;
mat4 forwardTranslate;



float x0 = 0.0f;
float yy0 = 0.0f;
float z0 = 0.0f;
float t = 0.0f;
float vx0 = 0.0f;
float vy0 = 0.0f;
float vz0 = 0.0f;


float Ax = 0.5f;
float Ay = 0.3f;
float Az = 0.4f;
float wx = 2.0f * 180.0f;
float wy = 180.0f;
float wz = 3.0f * 180.0f;
float phix = 0.0f;
float phiy = 180.0f / 2.0f;
float phiz = 180.0f / 4.0f;

Cylinder tubelight_room_1;

Shader shader_phong_color;

int main()
{
    printControls();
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
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    // glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);

    // Debug: print current working directory
    char cwd[1024];
    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        std::cout << "Current working directory: " << cwd << std::endl;
    }

    Shader shader("src/phong_color.vs", "src/phong_color.fs");
    Shader lightShader("src/lightShader.vs", "src/lightShader.fs");
    Shader shader_phong_color("src/phong_color.vs", "src/phong_color.fs");

    glEnable(GL_DEPTH_TEST);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    // Room - Start
    floor1 = Rectangle(10.0f, 10.0f, vec3(0.2f, 0.2f, 0.2f), vec3(0.4f, 0.4f, 0.4f), vec3(0.1f, 0.1f, 0.1f), 32);
    roof1 = Rectangle(10.0f, 10.0f, vec3(0.25f, 0.2f, 0.2f), vec3(0.5f, 0.4f, 0.4f), vec3(0.1f, 0.1f, 0.1f), 32);
    leftWall1 = Rectangle(10.0f, 5.0f, vec3(0.3f, 0.3f, 0.25f), vec3(0.6f, 0.6f, 0.5f), vec3(0.2f, 0.2f, 0.2f), 32);

    leftWall11 = Rectangle(4.0f, 5.0f, vec3(0.3f, 0.3f, 0.25f), vec3(0.6f, 0.6f, 0.5f), vec3(0.2f, 0.2f, 0.2f), 32);
    leftWall12 = Rectangle(2.0f, 2.0f, vec3(0.3f, 0.3f, 0.25f), vec3(0.6f, 0.6f, 0.5f), vec3(0.2f, 0.2f, 0.2f), 32);
    leftWall13 = Rectangle(4.0f, 5.0f, vec3(0.3f, 0.3f, 0.25f), vec3(0.6f, 0.6f, 0.5f), vec3(0.2f, 0.2f, 0.2f), 32);

    rightWall1 = Rectangle(10.0f, 5.0f, vec3(0.3f, 0.3f, 0.25f), vec3(0.6f, 0.6f, 0.5f), vec3(0.2f, 0.2f, 0.2f), 32);
    
    rightWall11 = Rectangle(4.0f, 5.0f, vec3(0.3f, 0.3f, 0.25f), vec3(0.6f, 0.6f, 0.5f), vec3(0.2f, 0.2f, 0.2f), 32);
    rightWall12 = Rectangle(2.0f, 2.0f, vec3(0.3f, 0.3f, 0.25f), vec3(0.6f, 0.6f, 0.5f), vec3(0.2f, 0.2f, 0.2f), 32);
    rightWall13 = Rectangle(4.0f, 5.0f, vec3(0.3f, 0.3f, 0.25f), vec3(0.6f, 0.6f, 0.5f), vec3(0.2f, 0.2f, 0.2f), 32);

    frontWall1 = Rectangle(10.0f, 5.0f, vec3(0.3f, 0.3f, 0.25f), vec3(0.6f, 0.6f, 0.5f), vec3(0.2f, 0.2f, 0.2f), 32);
    backWall1 = Rectangle(10.0f, 5.0f, vec3(0.3f, 0.3f, 0.25f), vec3(0.6f, 0.6f, 0.5f), vec3(0.2f, 0.2f, 0.2f), 32);
    // Room - End

    
    exercise_bike_cube_11 = Cube(0.2f, 0.3f, 0.3f, vec3(0.5f, 0.2f, 0.1f), vec3(1.0f, 0.4f, 0.1f), vec3(1.0f, 0.6f, 0.3f), 32);
    exercise_bike_cube_12 = Cube(0.2f, 0.3f, 0.3f, vec3(0.5f, 0.2f, 0.1f), vec3(1.0f, 0.4f, 0.1f), vec3(1.0f, 0.6f, 0.3f), 32);
    exercise_bike_cube_13 = Cube(0.2f, 0.3f, 0.3f, vec3(0.5f, 0.15f, 0.05f), vec3(1.0f, 0.3f, 0.05f), vec3(1.0f, 0.5f, 0.2f), 32);
    exercise_bike_cube_14 = Cube(0.2f, 0.3f, 0.3f, vec3(0.5f, 0.15f, 0.05f), vec3(1.0f, 0.3f, 0.05f), vec3(1.0f, 0.5f, 0.2f), 32);

    exercise_bike_xbar_11 = Cube(1.4f, 0.2f, 0.2f, vec3(0.4f, 0.1f, 0.05f), vec3(0.9f, 0.2f, 0.05f), vec3(1.0f, 0.4f, 0.2f), 32);
    exercise_bike_xbar_12 = Cube(1.4f, 0.2f, 0.2f, vec3(0.4f, 0.1f, 0.05f), vec3(0.9f, 0.2f, 0.05f), vec3(1.0f, 0.4f, 0.2f), 32);

    exercise_bike_zbar_11 = Cube(0.2f, 0.2f, 2.6f, vec3(0.2f, 0.2f, 0.22f), vec3(0.35f, 0.35f, 0.4f), vec3(0.7f, 0.7f, 0.75f), 32);

    exercise_bike_ybar_11 = Cube(0.2f, 1.8f, 0.2f, vec3(0.25f, 0.3f, 0.35f), vec3(0.4f, 0.45f, 0.5f), vec3(0.6f, 0.65f, 0.7f), 32);
    exercise_bike_ybar_12 = Cube(0.2f, 1.8f, 0.2f, vec3(0.25f, 0.3f, 0.35f), vec3(0.4f, 0.45f, 0.5f), vec3(0.6f, 0.65f, 0.7f), 32);

    exercise_bike_ybar_21 = Cube(0.2f, 2.5f, 0.2f, vec3(0.3f, 0.3f, 0.3f), vec3(0.5f, 0.5f, 0.5f), vec3(0.9f, 0.9f, 0.9f), 32);

    exercise_bike_ybar_31 = Cube(0.2f, 1.0f, 0.2f, vec3(0.2f, 0.2f, 0.2f), vec3(0.35f, 0.35f, 0.35f), vec3(0.7f, 0.7f, 0.7f), 32);
    exercise_bike_ybar_32 = Cube(0.2f, 1.4f, 0.2f, vec3(0.2f, 0.2f, 0.2f), vec3(0.35f, 0.35f, 0.35f), vec3(0.7f, 0.7f, 0.7f), 32);

    exercise_bike_wheel = Cylinder(0.5f, 0.5f, 0.08f, 100, 36, vec3(0.4f, 0.1f, 0.05f), vec3(0.9f, 0.2f, 0.05f), vec3(1.0f, 0.4f, 0.2f), 32);

    exercise_bike_seat = Cylinder(0.3f, 0.3f, 0.1f, 100, 36, vec3(0.15f, 0.15f, 0.2f), vec3(0.25f, 0.25f, 0.3f), vec3(0.4f, 0.4f, 0.45f), 32);

    exercise_bike_xhandle = Cylinder(0.05f, 0.05f, 1.0f, 100, 36, vec3(0.1f, 0.1f, 0.1f), vec3(0.2f, 0.2f, 0.2f), vec3(0.4f, 0.4f, 0.4f), 32);

    exercise_bike_yhandle1 = Cylinder(0.05f, 0.05f, 0.5f, 100, 36, vec3(0.1f, 0.1f, 0.1f), vec3(0.2f, 0.2f, 0.2f), vec3(0.4f, 0.4f, 0.4f), 32);
    exercise_bike_yhandle2 = Cylinder(0.05f, 0.05f, 0.5f, 100, 36, vec3(0.1f, 0.1f, 0.1f), vec3(0.2f, 0.2f, 0.2f), vec3(0.4f, 0.4f, 0.4f), 32);

    excrcise_bike_xpipe = Cylinder(0.05f, 0.05f, 0.6f, 100, 36, vec3(0.2f, 0.2f, 0.25f), vec3(0.35f, 0.35f, 0.4f), vec3(0.5f, 0.5f, 0.55f), 32);

    exercise_bike_ypipe1 = Cylinder(0.05f, 0.05f, 0.5f, 100, 36, vec3(0.2f, 0.2f, 0.25f), vec3(0.35f, 0.35f, 0.4f), vec3(0.5f, 0.5f, 0.55f), 32);
    exercise_bike_ypipe2 = Cylinder(0.05f, 0.05f, 0.5f, 100, 36, vec3(0.2f, 0.2f, 0.25f), vec3(0.35f, 0.35f, 0.4f), vec3(0.5f, 0.5f, 0.55f), 32);

    exercise_bike_padel1 = Cube(0.3f, 0.1f, 0.2f, vec3(0.15f, 0.15f, 0.15f), vec3(0.3f, 0.3f, 0.3f), vec3(0.5f, 0.5f, 0.5f), 32 );
    exercise_bike_padel2 = Cube(0.3f, 0.1f, 0.2f, vec3(0.15f, 0.15f, 0.15f), vec3(0.3f, 0.3f, 0.3f), vec3(0.5f, 0.5f, 0.5f), 32);
    // Exercise Bike - End
    
    stair_climber_stair1 = Cube(1.4f, 0.3f, 0.5f, vec3(0.05f, 0.1f, 0.3f), vec3(0.1f, 0.2f, 0.6f), vec3(0.3f, 0.5f, 0.9f), 32);
    stair_climber_stair2 = Cube(1.4f, 0.3f, 0.5f, vec3(0.05f, 0.1f, 0.28f), vec3(0.1f, 0.2f, 0.58f), vec3(0.3f, 0.5f, 0.9f), 32);
    stair_climber_stair3 = Cube(1.4f, 0.3f, 0.5f, vec3(0.08f, 0.12f, 0.32f), vec3(0.15f, 0.25f, 0.65f), vec3(0.35f, 0.55f, 0.95f), 32);
    stair_climber_stair4 = Cube(1.4f, 0.3f, 0.5f, vec3(0.05f, 0.1f, 0.3f), vec3(0.1f, 0.2f, 0.6f), vec3(0.3f, 0.5f, 0.9f), 32);
    stair_climber_stair5 = Cube(1.4f, 0.3f, 0.5f, vec3(0.08f, 0.13f, 0.31f), vec3(0.15f, 0.23f, 0.62f), vec3(0.35f, 0.53f, 0.92f), 32);
    stair_climber_stair6 = Cube(1.4f, 0.3f, 0.5f, vec3(0.05f, 0.11f, 0.32f), vec3(0.1f, 0.22f, 0.65f), vec3(0.3f, 0.52f, 0.95f), 32);
    //Stadium side rails (replaced with cylinders below)
    //stair_climber_left_st1 = Stadium(2.0f, 0.1f, 0.5f, 0.8f, 36, vec3(0.05f, 0.1f, 0.28f), vec3(0.1f, 0.2f, 0.58f), vec3(0.3f, 0.5f, 0.9f), 32);
    //stair_climber_right_st1 = Stadium(2.0f, 0.1f, 0.5f, 0.8f, 36, vec3(0.05f, 0.1f, 0.28f), vec3(0.1f, 0.2f, 0.58f), vec3(0.3f, 0.5f, 0.9f), 32);
    stair_climber_left_st1 = Cylinder(0.08f, 0.08f, 2.0f, 100, 36, vec3(0.05f, 0.1f, 0.28f), vec3(0.1f, 0.2f, 0.58f), vec3(0.3f, 0.5f, 0.9f), 32);
    stair_climber_right_st1 = Cylinder(0.08f, 0.08f, 2.0f, 100, 36, vec3(0.05f, 0.1f, 0.28f), vec3(0.1f, 0.2f, 0.58f), vec3(0.3f, 0.5f, 0.9f), 32);
    stair_climber_top_cu1 = Cube(1.6f, 0.1f, 0.6f, vec3(0.08f, 0.13f, 0.31f), vec3(0.15f, 0.23f, 0.62f), vec3(0.35f, 0.53f, 0.92f), 32);
    stair_climber_back_cu1 = Cube(1.6f, 2.5f, 0.1f, vec3(0.08f, 0.12f, 0.32f), vec3(0.15f, 0.25f, 0.65f), vec3(0.35f, 0.55f, 0.95f), 32);
    stair_climber_front_cu1 = Cube(1.6f, 0.4f, 0.4f, vec3(0.05f, 0.1f, 0.28f), vec3(0.1f, 0.2f, 0.58f), vec3(0.3f, 0.5f, 0.9f), 32);
    stair_climber_top_cy1 = Cylinder(0.08f, 0.08f, 1.0f, 100, 36, vec3(0.08f, 0.13f, 0.31f), vec3(0.15f, 0.23f, 0.62f), vec3(0.35f, 0.53f, 0.92f), 32);
    stair_climber_top_cu11 = Cube(0.8f, 0.4f, 0.1f, vec3(0.08f, 0.13f, 0.31f), vec3(0.15f, 0.23f, 0.62f), vec3(0.35f, 0.53f, 0.92f), 32);
    stair_climber_left_cy1 = Cylinder(0.04f, 0.04f, 1.5f, 100, 36, vec3(0.08f, 0.13f, 0.31f), vec3(0.15f, 0.23f, 0.62f), vec3(0.35f, 0.53f, 0.92f), 32);
    stair_climber_right_cy1 = Cylinder(0.04f, 0.04f, 1.5f, 100, 36, vec3(0.08f, 0.13f, 0.31f), vec3(0.15f, 0.23f, 0.62f), vec3(0.35f, 0.53f, 0.92f), 32);
    stair_climber_left_cy2 = Cylinder(0.04f, 0.04f, 0.4f, 100, 36, vec3(0.08f, 0.13f, 0.31f), vec3(0.15f, 0.23f, 0.62f), vec3(0.35f, 0.53f, 0.92f), 32);
    stair_climber_right_cy2 = Cylinder(0.04f, 0.04f, 0.4f, 100, 36, vec3(0.08f, 0.13f, 0.31f), vec3(0.15f, 0.23f, 0.62f), vec3(0.35f, 0.53f, 0.92f), 32);
    // Stair Climber - End

    // Elliptical Machine - Start

    eliptical_machine_left_zbar1 = Cube(0.05f, 0.05f, 1.1f, vec3(0.1f, 0.2f, 0.5f), vec3(0.2f, 0.4f, 0.95f), vec3(0.4f, 0.6f, 1.0f), 32);
    eliptical_machine_right_zbar1 = Cube(0.05f, 0.05f, 1.1f, vec3(0.1f, 0.2f, 0.5f), vec3(0.2f, 0.4f, 0.95f), vec3(0.4f, 0.6f, 1.0f), 32);

    eliptical_machine_left_ybar1 = Cube(0.05f, 1.0f, 0.05f, vec3(0.1f, 0.1f, 0.1f), vec3(0.2f, 0.2f, 0.2f), vec3(0.05f, 0.05f, 0.05f), 32);
    eliptical_machine_right_ybar1 = Cube(0.05f, 1.0f, 0.05f, vec3(0.1f, 0.1f, 0.1f), vec3(0.2f, 0.2f, 0.2f), vec3(0.05f, 0.05f, 0.05f), 32);

    eliptical_machine_left_cy1 = Cylinder(0.2f, 0.2f, 0.05f, 100, 36, vec3(0.15f, 0.3f, 0.6f), vec3(0.3f, 0.5f, 0.95f), vec3(0.5f, 0.7f, 1.0f), 32);
    eliptical_machine_right_cy1 = Cylinder(0.2f, 0.2f, 0.05f, 100, 36, vec3(0.15f, 0.3f, 0.6f), vec3(0.3f, 0.5f, 0.95f), vec3(0.5f, 0.7f, 1.0f), 32);

    eliptical_machine_mid_cyz1 = Cylinder(0.025f, 0.025f, 1.2f, 100, 36, vec3(0.9f, 0.9f, 0.9f), vec3(0.8f, 0.8f, 0.8f), vec3(0.6f, 0.6f, 0.6f), 32);
    
    eliptical_machine_mid_cyy1 = Cylinder(0.025f, 0.025f, 1.0f, 100, 36, vec3(0.9f, 0.9f, 0.9f), vec3(0.8f, 0.8f, 0.8f), vec3(0.6f, 0.6f, 0.6f), 32);
    eliptical_machine_mid_cyy2 = Cylinder(0.025f, 0.025f, 0.25f, 100, 36, vec3(0.9f, 0.9f, 0.9f), vec3(0.8f, 0.8f, 0.8f), vec3(0.6f, 0.6f, 0.6f), 32);
    
    eliptical_machine_mid_cyx1 = Cylinder(0.025f, 0.025f, 0.5f, 100, 36, vec3(0.9f, 0.9f, 0.9f), vec3(0.8f, 0.8f, 0.8f), vec3(0.6f, 0.6f, 0.6f), 32);
    eliptical_machine_mid_cyx2 = Cylinder(0.025f, 0.025f, 0.5f, 100, 36, vec3(0.9f, 0.9f, 0.9f), vec3(0.8f, 0.8f, 0.8f), vec3(0.6f, 0.6f, 0.6f), 32);
    eliptical_machine_mid_cyx3 = Cylinder(0.015f, 0.015f, 0.35f, 100, 36, vec3(0.9f, 0.9f, 0.9f), vec3(0.8f, 0.8f, 0.8f), vec3(0.6f, 0.6f, 0.6f), 32);
    eliptical_machine_mid_cyx4 = Cylinder(0.015f, 0.015f, 0.4f, 100, 36, vec3(0.9f, 0.9f, 0.9f), vec3(0.8f, 0.8f, 0.8f), vec3(0.6f, 0.6f, 0.6f), 32);

    eliptical_machine_left_xbar1 = Cube(0.1f, 0.06f, 0.15f, vec3(0.1f, 0.1f, 0.1f), vec3(0.2f, 0.2f, 0.2f), vec3(0.05f, 0.05f, 0.05f), 32);
    eliptical_machine_right_xbar1 = Cube(0.1f, 0.06f, 0.15f, vec3(0.1f, 0.1f, 0.1f), vec3(0.2f, 0.2f, 0.2f), vec3(0.05f, 0.05f, 0.05f), 32);
    eliptical_machine_mid_board = Cube(0.25f, 0.02f, 0.15f, vec3(0.1f, 0.1f, 0.1f), vec3(0.2f, 0.2f, 0.2f), vec3(0.05f, 0.05f, 0.05f), 32);
    // Eliptical Machine - End



    tubelight_room_1 = Cylinder(0.05f, 0.05f, 2.0f, 1, 36, vec3(0.1f, 0.1f, 0.1f), vec3(0.2f, 0.2f, 0.2f), vec3(0.05f, 0.05f, 0.05f), 32);

    while (!glfwWindowShouldClose(window))
    {
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // Query actual framebuffer size to ensure adaptive resizing
        // Must use glfwGetFramebufferSize (not glfwGetWindowSize) for correct
        // pixel coordinates on macOS Retina/HiDPI displays
        int currentWidth, currentHeight;
        glfwGetFramebufferSize(window, &currentWidth, &currentHeight);
        if (currentWidth != (int)SCR_WIDTH || currentHeight != (int)SCR_HEIGHT) {
            SCR_WIDTH = currentWidth;
            SCR_HEIGHT = currentHeight;
        }

        processInput(window);

        glClearColor(0.5f, 0.5f, 0.5f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 model = glm::mat4(1.0f);
        
        // Calculate viewport dimensions maintaining 4:3 aspect ratio (800x600)
        float targetAspect = 800.0f / 600.0f;  // 4:3 ratio = 1.333
        
        // Calculate dimensions for 2x2 grid with proper aspect ratio
        int vpWidth = SCR_WIDTH / 2;
        int vpHeight = SCR_HEIGHT / 2;
        
        // Adjust to maintain aspect ratio
        float actualAspect = (float)vpWidth / (float)vpHeight;
        if (actualAspect > targetAspect) {
            // Width is too large, shrink it
            vpWidth = (int)(vpHeight * targetAspect);
        } else {
            // Height is too large, shrink it
            vpHeight = (int)(vpWidth / targetAspect);
        }
        
        // Switch between perspective and orthographic projection
        float aspect = (float)vpWidth / (float)vpHeight;
        glm::mat4 halfProjection;
        if (isPerspective) {
            halfProjection = manualPerspective6(glm::radians(camera.Zoom), aspect, 0.1f, 100.0f);
        } else {
            // Increased orthoScale for better view of entire gymnasium
            float orthoScale = 15.0f;
            halfProjection = glm::ortho(-orthoScale * aspect, orthoScale * aspect, 
                                        -orthoScale, orthoScale, -100.0f, 100.0f);
        }

        for (int i = 0; i < 4; i++) {
            // Calculate centered position for each viewport
            int offsetX = (SCR_WIDTH - (vpWidth * 2)) / 2;
            int offsetY = (SCR_HEIGHT - (vpHeight * 2)) / 2;
            
            int x = offsetX + (i % 2) * vpWidth;
            int y = offsetY + (i < 2 ? vpHeight : 0);
            int w = vpWidth;
            int h = vpHeight;

            if (i == activeViewportID) {
                glViewport(x, y, w, h);
                glEnable(GL_SCISSOR_TEST);
                glScissor(x, y, w, h);
                glClearColor(1.0f, 0.0f, 0.0f, 1.0f);
                glClear(GL_COLOR_BUFFER_BIT);

                int border = 4;
                x += border;
                y += border;
                w -= border * 2;
                h -= border * 2;
            }

            glViewport(x, y, w, h);
            glEnable(GL_SCISSOR_TEST);
            glScissor(x, y, w, h);
            glClearColor(0.5f, 0.5f, 0.5f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            applyViewportLightingState(i);

            // All viewports use the same camera view
            BasicCamera camView = camera;

            renderScene(shader, model, camView, halfProjection);
        }

        glDisable(GL_SCISSOR_TEST);
        glViewport(0, 0, SCR_WIDTH, SCR_HEIGHT);
        
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}

void processInput(GLFWwindow* window)
{
    // Quit
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    // 1. CAMERA MOVEMENT (W, S, A, D, E, R)
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera.MoveForward(deltaTime);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera.MoveBackward(deltaTime);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera.MoveLeft(deltaTime);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera.MoveRight(deltaTime);
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
        camera.MoveUp(deltaTime);
    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS)
        camera.MoveDown(deltaTime);

    // 2. CAMERA ROTATION (X, Y, Z)
    float rotStep = camera.RotationSpeed * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS)
        camera.AddPitch(rotStep);
    if (glfwGetKey(window, GLFW_KEY_Y) == GLFW_PRESS)
        camera.AddYaw(rotStep);
    if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS)
        camera.AddRoll(rotStep);

    // 3. CAMERA MODES (F, B)
    if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS)
        camera.OrbitAroundLookAt(deltaTime);
    if (glfwGetKey(window, GLFW_KEY_B) == GLFW_PRESS) {
        isPerspective = true;
        camera.eye = glm::vec3(5.0f, 3.0f, 4.0f);
        camera.lookAt = glm::vec3(0.0f, 0.0f, 0.0f);
        camera.Yaw = -135.0f;
        camera.Pitch = -35.0f;
        camera.Roll = 0.0f;
        camera.update();
        cout << "Camera reset to default position" << endl;
    }
    
    // Directional Light (Key 1) - active viewport only
    static bool key1Pressed = false;
    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS && !key1Pressed) {
        viewports[activeViewportID].dirLightOn = !viewports[activeViewportID].dirLightOn;
        cout << "Viewport " << activeViewportID << " Directional Light: " << (viewports[activeViewportID].dirLightOn ? "ON" : "OFF") << endl;
        key1Pressed = true;
    } else if (glfwGetKey(window, GLFW_KEY_1) == GLFW_RELEASE) {
        key1Pressed = false;
    }

    // Point Lights (Key 2) - active viewport only
    static bool key2Pressed = false;
    if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS && !key2Pressed) {
        viewports[activeViewportID].pointLightOn = !viewports[activeViewportID].pointLightOn;
        cout << "Viewport " << activeViewportID << " Point Lights: " << (viewports[activeViewportID].pointLightOn ? "ON" : "OFF") << endl;
        key2Pressed = true;
    } else if (glfwGetKey(window, GLFW_KEY_2) == GLFW_RELEASE) {
        key2Pressed = false;
    }

    // Spot Lights (Key 3) - active viewport only
    static bool key3Pressed = false;
    if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS && !key3Pressed) {
        viewports[activeViewportID].spotLightOn = !viewports[activeViewportID].spotLightOn;
        cout << "Viewport " << activeViewportID << " Spot Lights: " << (viewports[activeViewportID].spotLightOn ? "ON" : "OFF") << endl;
        key3Pressed = true;
    } else if (glfwGetKey(window, GLFW_KEY_3) == GLFW_RELEASE) {
        key3Pressed = false;
    }

    // Ambient Light (Key 5) - active viewport only
    static bool key5Pressed = false;
    if (glfwGetKey(window, GLFW_KEY_5) == GLFW_PRESS && !key5Pressed) {
        viewports[activeViewportID].ambientOn = !viewports[activeViewportID].ambientOn;
        cout << "Viewport " << activeViewportID << " Ambient: " << (viewports[activeViewportID].ambientOn ? "ON" : "OFF") << endl;
        key5Pressed = true;
    } else if (glfwGetKey(window, GLFW_KEY_5) == GLFW_RELEASE) {
        key5Pressed = false;
    }

    // Diffuse Light (Key 6) - active viewport only
    static bool key6Pressed = false;
    if (glfwGetKey(window, GLFW_KEY_6) == GLFW_PRESS && !key6Pressed) {
        viewports[activeViewportID].diffuseOn = !viewports[activeViewportID].diffuseOn;
        cout << "Viewport " << activeViewportID << " Diffuse: " << (viewports[activeViewportID].diffuseOn ? "ON" : "OFF") << endl;
        key6Pressed = true;
    } else if (glfwGetKey(window, GLFW_KEY_6) == GLFW_RELEASE) {
        key6Pressed = false;
    }

    // Specular Light (Key 7) - active viewport only
    static bool key7Pressed = false;
    if (glfwGetKey(window, GLFW_KEY_7) == GLFW_PRESS && !key7Pressed) {
        viewports[activeViewportID].specularOn = !viewports[activeViewportID].specularOn;
        cout << "Viewport " << activeViewportID << " Specular: " << (viewports[activeViewportID].specularOn ? "ON" : "OFF") << endl;
        key7Pressed = true;
    } else if (glfwGetKey(window, GLFW_KEY_7) == GLFW_RELEASE) {
        key7Pressed = false;
    }

    // Active viewport select (Key 8)
    if (glfwGetKey(window, GLFW_KEY_8) == GLFW_PRESS && !key8Pressed) {
        activeViewportID = (activeViewportID + 1) % 4;
        cout << "Active Viewport: " << activeViewportID << endl;
        key8Pressed = true;
    } else if (glfwGetKey(window, GLFW_KEY_8) == GLFW_RELEASE) {
        key8Pressed = false;
    }

    //  Equipment Movement (Mac Compatible - using number keys with state tracking)
    static bool key4Pressed = false;
    static bool key9Pressed = false;
    static bool key0Pressed = false;
    
    if (glfwGetKey(window, GLFW_KEY_4) == GLFW_PRESS && !key4Pressed) {
        exerciseBikeOn = !exerciseBikeOn;
        cout << "Exercise Bike: " << (exerciseBikeOn ? "ON" : "OFF") << endl;
        key4Pressed = true;
    } else if (glfwGetKey(window, GLFW_KEY_4) == GLFW_RELEASE) {
        key4Pressed = false;
    }
    
    if (glfwGetKey(window, GLFW_KEY_9) == GLFW_PRESS && !key9Pressed) {
        stairClimberOn = !stairClimberOn;
        cout << "Stair Climber: " << (stairClimberOn ? "ON" : "OFF") << endl;
        key9Pressed = true;
    } else if (glfwGetKey(window, GLFW_KEY_9) == GLFW_RELEASE) {
        key9Pressed = false;
    }
    
    if (glfwGetKey(window, GLFW_KEY_0) == GLFW_PRESS && !key0Pressed) {
        ellipticalMachineOn = !ellipticalMachineOn;
        cout << "Elliptical Machine: " << (ellipticalMachineOn ? "ON" : "OFF") << endl;
        key0Pressed = true;
    } else if (glfwGetKey(window, GLFW_KEY_0) == GLFW_RELEASE) {
        key0Pressed = false;
    }
    
    // Preset Views
    // UP ARROW -> Isometric View (Orthographic)
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
        isPerspective = false;
        // Gymnasium center at (-5, 2.5, -5)
        // Position camera at isometric angle from gymnasium center
        camera.eye = glm::vec3(10.0f, 15.0f, 10.0f);
        camera.lookAt = glm::vec3(-5.0f, 2.5f, -5.0f);
        // Isometric angles: Yaw -135° (looking from +X+Z towards -X-Z)
        camera.Yaw = -135.0f;
        camera.Pitch = -35.264f;
        camera.Roll = 0.0f;
        camera.update();
        cout << "View: Isometric (Orthographic)" << endl;
    }

    // DOWN ARROW -> Top View (Orthographic)
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
        isPerspective = false;
        // Position camera directly above gymnasium center, looking straight down
        camera.eye = glm::vec3(-5.0f, 25.0f, -5.0f);
        camera.lookAt = glm::vec3(-5.0f, 0.0f, -5.0f);
        // Looking straight down (-Y direction)
        camera.Yaw = -90.0f;
        camera.Pitch = -89.0f;
        camera.Roll = 0.0f;
        camera.update();
        cout << "View: Top (Orthographic)" << endl;
    }

    // LEFT ARROW -> Side View (Orthographic)
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
        isPerspective = false;
        // Gymnasium spans (-10,0,-10) to (0,5,0), center at (-5, 2.5, -5)
        // Place camera on the +X side, looking along -X at the gymnasium
        camera.eye = glm::vec3(10.0f, 2.5f, -5.0f);
        camera.lookAt = glm::vec3(-5.0f, 2.5f, -5.0f);
        // Yaw=180 -> cos(180)=-1, sin(180)=0 -> Front=(-1,0,0) looking along -X
        camera.Yaw = 180.0f;
        camera.Pitch = 0.0f;
        camera.Roll = 0.0f;
        camera.update();
        cout << "View: Side (Orthographic)" << endl;
    }

    // RIGHT ARROW -> Inside View (Perspective)
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
        isPerspective = true;
        // Gymnasium spans (-10,0,-10) to (0,5,0), center at (-5, 2.5, -5)
        // Place camera inside near the (0,0,0) corner, looking diagonally into the gym
        camera.eye = glm::vec3(-1.5f, 2.0f, -1.5f);
        camera.lookAt = glm::vec3(-5.0f, 2.0f, -5.0f);
        // Yaw=-135 -> cos(-135)=-0.707, sin(-135)=-0.707 -> Front=(-0.707,0,-0.707)
        // Looking diagonally into the gym toward the opposite corner
        camera.Yaw = -135.0f;
        camera.Pitch = 0.0f;
        camera.Roll = 0.0f;
        camera.update();
        cout << "View: Inside (Perspective)" << endl;
    }

    // M KEY -> Side View (Orthographic)
    if (glfwGetKey(window, GLFW_KEY_M) == GLFW_PRESS) {
        isPerspective = false;
        // Position camera on the right side (+X), looking towards -X
        camera.eye = glm::vec3(25.0f, 3.0f, 0.0f);
        camera.lookAt = glm::vec3(0.0f, 3.0f, 0.0f);
        // Looking along -X direction (towards the left)
        camera.Yaw = -180.0f;
        camera.Pitch = 0.0f;
        camera.Roll = 0.0f;
        camera.update();
        cout << "View: Side (Orthographic)" << endl;
    }

    // N KEY -> Default Perspective View
    if (glfwGetKey(window, GLFW_KEY_N) == GLFW_PRESS) {
        isPerspective = true;
        // Default perspective: slightly elevated, looking at center
        camera.eye = glm::vec3(8.0f, 5.0f, 8.0f);
        camera.lookAt = glm::vec3(0.0f, 2.0f, 0.0f);
        camera.Yaw = -135.0f;
        camera.Pitch = -25.0f;
        camera.Roll = 0.0f;
        camera.update();
        cout << "View: Default (Perspective)" << endl;
    }
    
    // Switching Shaders
    
}
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    SCR_WIDTH = width;
    SCR_HEIGHT = height;
    // Update mouse tracking coordinates
    lastX = SCR_WIDTH / 2.0f;
    lastY = SCR_HEIGHT / 2.0f;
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

    // Camera class has ProcessMouseMovement for mouse look
    camera.ProcessMouseMovement(xoffset, yoffset);
}
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    camera.ProcessMouseScroll(static_cast<float>(yoffset));
}

void applyViewportLightingState(int viewportIndex)
{
    const ViewportState& s = viewports[viewportIndex];
    ambientLightOn = s.ambientOn;
    diffuseLightOn = s.diffuseOn;
    specularLightOn = s.specularOn;
    dirLightOn = s.dirLightOn;

    for (size_t i = 0; i < pointLightOn.size(); i++) {
        pointLightOn[i] = s.pointLightOn;
    }
    for (size_t i = 0; i < spotLightOn.size(); i++) {
        spotLightOn[i] = s.spotLightOn;
    }
}

void checkLighting(Shader& shader)
{
    // Directional Light
    {
        float lightValue = dirLightOn ? 1.0f : 0.0f;
        float ambientValue = ambientLightOn ? 0.05f : 0.0f;
        float diffuseValue = diffuseLightOn ? 0.3f : 0.0f;
        float specularValue = specularLightOn ? 0.3f : 0.0f;

        shader.setVec3("dirLight.ambient", ambientValue * lightValue, ambientValue * lightValue, ambientValue * lightValue);
        shader.setVec3("dirLight.diffuse", diffuseValue * lightValue, diffuseValue * lightValue, diffuseValue * lightValue);
        shader.setVec3("dirLight.specular", specularValue * lightValue, specularValue * lightValue, specularValue * lightValue);
    }
    
    // Point Lights
    for (int i = 0; i < 5; i++) {
        float lightValue = pointLightOn[i] ? 1.0f : 0.0f;
        float ambientValue = ambientLightOn ? 0.3f : 0.0f;
        float diffuseValue = diffuseLightOn ? 0.3f : 0.0f;
        float specularValue = specularLightOn ? 0.3f : 0.0f;

        shader.setVec3("pointLights[" + std::to_string(i * 2) + "].ambient", ambientValue * lightValue, ambientValue * lightValue, ambientValue * lightValue);
        shader.setVec3("pointLights[" + std::to_string(i * 2) + "].diffuse", diffuseValue * lightValue, diffuseValue * lightValue, diffuseValue * lightValue);
        shader.setVec3("pointLights[" + std::to_string(i * 2) + "].specular", specularValue * lightValue, specularValue * lightValue, specularValue * lightValue);

        shader.setVec3("pointLights[" + std::to_string(i * 2 + 1) + "].ambient", ambientValue * lightValue, ambientValue * lightValue, ambientValue * lightValue);
        shader.setVec3("pointLights[" + std::to_string(i * 2 + 1) + "].diffuse", diffuseValue * lightValue, diffuseValue * lightValue, diffuseValue * lightValue);
        shader.setVec3("pointLights[" + std::to_string(i * 2 + 1) + "].specular", specularValue * lightValue, specularValue * lightValue, specularValue * lightValue);
    }

    // Spot Lights
    for (int i = 0; i < 5; i++)
    {
        float lightValue = spotLightOn[i] ? 1.0f : 0.0f;
        float ambientValue = ambientLightOn ? 1.0f : 0.0f;
        float diffuseValue = diffuseLightOn ? 1.0f : 0.0f;
        float specularValue = specularLightOn ? 1.0f : 0.0f;

        shader.setVec3("spotLights[" + to_string(i) + "].ambient", ambientValue * lightValue, ambientValue * lightValue, ambientValue * lightValue);
        shader.setVec3("spotLights[" + to_string(i) + "].diffuse", diffuseValue * lightValue, diffuseValue * lightValue, diffuseValue * lightValue);
        shader.setVec3("spotLights[" + to_string(i) + "].specular", specularValue * lightValue, specularValue * lightValue, specularValue * lightValue);
    }
}
void drawRoom(Shader& shader, mat4 model, bool left, bool right) {
    mat4 tubelight_room_1_model = translate(model, vec3(0.0f, 5.0f, 1.0f));
    tubelight_room_1_model = customRotate(tubelight_room_1_model, 90.0f, vec3(0.0f, 0.0f, 1.0f));
    tubelight_room_1.drawColor(shader, tubelight_room_1_model);

    mat4 tubelight_room_2_model = translate(model, vec3(0.0f, 5.0f, -1.0f));
    tubelight_room_2_model = customRotate(tubelight_room_2_model, 90.0f, vec3(0.0f, 0.0f, 1.0f));
    tubelight_room_1.drawColor(shader, tubelight_room_2_model);

    mat4 roof1Model = translate(model, vec3(0.0f, 5.0f, 0.0f));
    roof1Model = customRotate(roof1Model, 180.0f, vec3(0.0f, 0.0f, 1.0f));

    mat4 leftWall1Model = translate(model, vec3(-5.0f, 2.5f, 0.0f));
    leftWall1Model = customRotate(leftWall1Model, -90.0f, vec3(1.0f, 0.0f, 0.0f));
    leftWall1Model = customRotate(leftWall1Model, -90.0f, vec3(0.0f, 0.0f, 1.0f));

    mat4 left_wall_11_model = translate(model, vec3(-5.0f, 2.5f, -3.0f));
    left_wall_11_model = customRotate(left_wall_11_model, -90.0f, vec3(1.0f, 0.0f, 0.0f));
    left_wall_11_model = customRotate(left_wall_11_model, -90.0f, vec3(0.0f, 0.0f, 1.0f));

    mat4 left_wall_12_model = translate(model, vec3(-5.0f, 4.0f, 0.0f));
    left_wall_12_model = customRotate(left_wall_12_model, -90.0f, vec3(1.0f, 0.0f, 0.0f));
    left_wall_12_model = customRotate(left_wall_12_model, -90.0f, vec3(0.0f, 0.0f, 1.0f));

    mat4 left_wall_13_model = translate(model, vec3(-5.0f, 2.5f, 3.0f));
    left_wall_13_model = customRotate(left_wall_13_model, -90.0f, vec3(1.0f, 0.0f, 0.0f));
    left_wall_13_model = customRotate(left_wall_13_model, -90.0f, vec3(0.0f, 0.0f, 1.0f));

    mat4 rightWall1Model = translate(model, vec3(5.0f, 2.5f, 0.0f));
    rightWall1Model = customRotate(rightWall1Model, -90.0f, vec3(1.0f, 0.0f, 0.0f));
    rightWall1Model = customRotate(rightWall1Model, -90.0f, vec3(0.0f, 0.0f, 1.0f));

    mat4 right_wall_11_model = translate(model, vec3(5.0f, 2.5f, -3.0f));
    right_wall_11_model = customRotate(right_wall_11_model, -90.0f, vec3(1.0f, 0.0f, 0.0f));
    right_wall_11_model = customRotate(right_wall_11_model, -90.0f, vec3(0.0f, 0.0f, 1.0f));

    mat4 right_wall_12_model = translate(model, vec3(5.0f, 4.0f, 0.0f));
    right_wall_12_model = customRotate(right_wall_12_model, -90.0f, vec3(1.0f, 0.0f, 0.0f));
    right_wall_12_model = customRotate(right_wall_12_model, -90.0f, vec3(0.0f, 0.0f, 1.0f));

    mat4 right_wall_13_model = translate(model, vec3(5.0f, 2.5f, 3.0f));
    right_wall_13_model = customRotate(right_wall_13_model, -90.0f, vec3(1.0f, 0.0f, 0.0f));
    right_wall_13_model = customRotate(right_wall_13_model, -90.0f, vec3(0.0f, 0.0f, 1.0f));

    mat4 frontWall1Model = translate(model, vec3(0.0f, 2.5f, -5.0f));
    frontWall1Model = customRotate(frontWall1Model, 90.0f, vec3(1.0f, 0.0f, 0.0f));

    mat4 backWall1Model = translate(model, vec3(0.0f, 2.5f, 5.0f));
    backWall1Model = customRotate(backWall1Model, 90.0f, vec3(1.0f, 0.0f, 0.0f));

    floor1.drawColor(shader, model);
    roof1.drawColor(shader, roof1Model);
    left = false;   // right wall gets door gap (3 segments)
    right = true;
    if (right) {
        leftWall1.drawColor(shader, leftWall1Model);
    }
    else {
        leftWall11.drawColor(shader, left_wall_11_model);
        leftWall12.drawColor(shader, left_wall_12_model);
        leftWall13.drawColor(shader, left_wall_13_model);
    }

    if (left) {
        rightWall1.drawColor(shader, rightWall1Model);
    }
    else {
        rightWall11.drawColor(shader, right_wall_11_model);
        rightWall12.drawColor(shader, right_wall_12_model);
        rightWall13.drawColor(shader, right_wall_13_model);
    }
    
    frontWall1.drawColor(shader, frontWall1Model);
    backWall1.drawColor(shader, backWall1Model);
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
    exercise_bike_ybar_11_model = customRotate(exercise_bike_ybar_11_model, 30.0f, vec3(1.0f, 0.0f, 0.0f));
    mat4 exercise_bike_ybar_12_model = translate(model, vec3(+0.2f, 0.9f, -0.95f));
    exercise_bike_ybar_12_model = customRotate(exercise_bike_ybar_12_model, 30.0f, vec3(1.0f, 0.0f, 0.0f));

    mat4 exercise_bike_ybar_21_model = translate(model, vec3(0.0f, 0.9f, 0.36f));
    exercise_bike_ybar_21_model = customRotate(exercise_bike_ybar_21_model, -55.0f, vec3(1.0f, 0.0f, 0.0f));

    mat4 exercise_bike_ybar_31_model = translate(model, vec3(0.0f, 2.0f, -0.4f));
    exercise_bike_ybar_31_model = customRotate(exercise_bike_ybar_31_model, 20.0f, vec3(1.0f, 0.0f, 0.0f));
    mat4 exercise_bike_ybar_32_model = translate(model, vec3(0.0f, 1.0f, 1.4f));
    exercise_bike_ybar_32_model = customRotate(exercise_bike_ybar_32_model, 20.0f, vec3(1.0f, 0.0f, 0.0f));

    if (exerciseBikeOn) {
        exercise_bike_wheel_angle += 0.5;
    }

    mat4 exercise_bike_wheel_model = translate(model, vec3(0.0f, 0.8f, -0.6f));
    exercise_bike_wheel_model = customRotate(exercise_bike_wheel_model, -exercise_bike_wheel_angle, vec3(1.0f, 0.0f, 0.0f));
    exercise_bike_wheel_model = customRotate(exercise_bike_wheel_model, 90.0f, vec3(0.0f, 0.0f, 1.0f));

    mat4 exercise_bike_seat_model = translate(model, vec3(0.0f, 1.68f, 1.64f));

    mat4 exercise_bike_xhandle_model = translate(model, vec3(0.0f, 2.4f, -0.2f));
    exercise_bike_xhandle_model = customRotate(exercise_bike_xhandle_model, 90.0f, vec3(0.0f, 0.0f, 1.0f));

    mat4 exercise_bike_yhandle1_model = translate(model, vec3(-0.5f, 2.25f, -0.1f));
    exercise_bike_yhandle1_model = customRotate(exercise_bike_yhandle1_model, 150.0f, vec3(1.0f, 0.0f, 0.0f));
    mat4 exercise_bike_yhandle2_model = translate(model, vec3(+0.5f, 2.25f, -0.1f));
    exercise_bike_yhandle2_model = customRotate(exercise_bike_yhandle2_model, 150.0f, vec3(1.0f, 0.0f, 0.0f));

    mat4 exercise_bike_xpipe_model = translate(model, vec3(0.0f, 0.8f, 1.0f));
    exercise_bike_xpipe_model = customRotate(exercise_bike_xpipe_model, -exercise_bike_wheel_angle, vec3(1.0f, 0.0f, 0.0f));
    exercise_bike_xpipe_model = customRotate(exercise_bike_xpipe_model, 90.0f, vec3(0.0f, 0.0f, 1.0f));

    mat4 exercise_bike_ypipe1_model = translate(model, vec3(0.25f, 1.05f, 1.0f));
    mat4 inverseTranslate = translate(mat4(1.0f), vec3(-0.25f, -0.80f, -1.0f) - equipmentPosition - room_position);
    mat4 pivotRotate = customRotate(mat4(1.0f), -exercise_bike_wheel_angle, vec3(1.0f, 0.0f, 0.0f));
    mat4 forwardTranslate = translate(mat4(1.0f), vec3(0.25f, 0.80f, 1.0f) + equipmentPosition + room_position);
    exercise_bike_ypipe1_model = forwardTranslate * pivotRotate * inverseTranslate * exercise_bike_ypipe1_model;

    mat4 exercise_bike_ypipe2_model = translate(model, vec3(-0.25f, 1.05f - 0.5f, 1.0f));
    inverseTranslate = translate(mat4(1.0f), vec3(-0.25f, -0.80f, -1.0f) - equipmentPosition - room_position);
    pivotRotate = customRotate(mat4(1.0f), -exercise_bike_wheel_angle - 360.0f, vec3(1.0f, 0.0f, 0.0f));
    forwardTranslate = translate(mat4(1.0f), vec3(0.25f, 0.80f, 1.0f) + equipmentPosition + room_position);
    exercise_bike_ypipe2_model = forwardTranslate * pivotRotate * inverseTranslate * exercise_bike_ypipe2_model;

    mat4 exercise_bike_padel1_model = translate(model, vec3(0.40f, 1.05f + 0.5f / 2.0f, 1.0f));
    inverseTranslate = translate(mat4(1.0f), vec3(-0.25f, -0.80f, -1.0f) - equipmentPosition - room_position);
    pivotRotate = customRotate(mat4(1.0f), -exercise_bike_wheel_angle, vec3(1.0f, 0.0f, 0.0f));
    forwardTranslate = translate(mat4(1.0f), vec3(0.25f, 0.80f, 1.0f) + equipmentPosition + room_position);
    exercise_bike_padel1_model = forwardTranslate * pivotRotate * inverseTranslate * exercise_bike_padel1_model;

    mat4 exercise_bike_padel2_model = translate(model, vec3(-0.40f, 0.55f - 0.5f / 2.0f, 1.0f));
    inverseTranslate = translate(mat4(1.0f), vec3(-0.25f, -0.80f, -1.0f) - equipmentPosition - room_position);
    pivotRotate = customRotate(mat4(1.0f), -exercise_bike_wheel_angle - 360.0f, vec3(1.0f, 0.0f, 0.0f));
    forwardTranslate = translate(mat4(1.0f), vec3(0.25f, 0.80f, 1.0f) + equipmentPosition + room_position);
    exercise_bike_padel2_model = forwardTranslate * pivotRotate * inverseTranslate * exercise_bike_padel2_model;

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
void drawStairClimber(Shader& shader, mat4 model, vec3 roomPos, vec3 equipmentPos, vec3 equipmentRot) {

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

    //mat4 reverse_translate = translate(mat4(1.0f), -(roomPos + equipmentPos + vec3(0.0f, 1.75f, -0.25f)));
    //mat4 rotate_x = customRotate(mat4(1.0f), 0.0f, vec3(1.0f, 0.0f, 0.0f));
    //mat4 rotate_y = customRotate(mat4(1.0f), 180.0f, vec3(0.0f, 1.0f, 0.0f));
    //mat4 rotate_z = customRotate(mat4(1.0f), 0.0f, vec3(0.0f, 0.0f, 1.0f));
    //mat4 forward_translate = translate(mat4(1.0f), +(roomPos + equipmentPos + vec3(0.0f, 1.75f, -0.25f)));

    //stair_climber_stair1_model = forward_tåranslate * rotate_y * reverse_translate * stair_climber_stair1_model;
    //stair_climber_stair1_model = _rotateAroundPivot(stair_climber_stair1_model, roomPos + equipmentPos + vec3(0.0f, 1.75f, -0.25f), equipmentRot);
    mat4 stair_climber_stair2_model = translate(model, vec3(0.0f + tx2, 1.50f + ty2 + 1.0f, 0.0f + tz2));
    //stair_climber_stair2_model = _rotateAroundPivot(stair_climber_stair2_model, roomPos + equipmentPos + vec3(0.0f, 1.25f, +0.25f), equipmentRot);
    mat4 stair_climber_stair3_model = translate(model, vec3(0.0f + tx3, 1.25f + ty3 + 1.0f, +0.25f + tz3));
    //stair_climber_stair3_model = _rotateAroundPivot(stair_climber_stair3_model, roomPos + equipmentPos + vec3(0.0f, 0.75f, +0.75f), equipmentRot);
    mat4 stair_climber_stair4_model = translate(model, vec3(0.0f + tx4, 1.0f + ty4 + 1.0f, +0.50f + tz4));
    //stair_climber_stair4_model = _rotateAroundPivot(stair_climber_stair4_model, roomPos + equipmentPos + vec3(0.0f, 0.25f, +0.25f), equipmentRot);
    mat4 stair_climber_stair5_model = translate(model, vec3(0.0f + tx5, 1.25f + ty5 + 1.0f, 0.0f + tz5));
    //stair_climber_stair5_model = _rotateAroundPivot(stair_climber_stair5_model, roomPos + equipmentPos + vec3(0.0f, 0.75f, -0.25f), equipmentRot);
    mat4 stair_climber_stair6_model = translate(model, vec3(0.0f + tx6, 1.50f + ty6 + 1.0f, -0.25f + tz6));
    //stair_climber_stair6_model = _rotateAroundPivot(stair_climber_stair6_model, roomPos + equipmentPos + vec3(0.0f, 1.25f, -0.75f), equipmentRot);

    mat4 stair_climber_left_st1_model = translate(model, vec3(-0.8f, 1.0f, 0.0f));
    stair_climber_left_st1_model = customRotate(stair_climber_left_st1_model, 90.0f, vec3(1.0f, 0.0f, 0.0f));

    pivotPoint = roomPos + equipmentPos + vec3(-0.8f, 1.0f, 0.0f);
    reverseTranslate = translate(mat4(1.0f), -pivotPoint);
    rotatePivot = customRotate(mat4(1.0f), 45.0f, vec3(1.0f, 0.0f, 0.0f));
    forwardTranslate = translate(mat4(1.0f), pivotPoint);
    stair_climber_left_st1_model = forwardTranslate * rotatePivot * reverseTranslate * stair_climber_left_st1_model;

    mat4 stair_climber_right_st1_model = translate(model, vec3(0.8f, 1.0f, 0.0f));
    stair_climber_right_st1_model = customRotate(stair_climber_right_st1_model, 90.0f, vec3(1.0f, 0.0f, 0.0f));
    pivotPoint = roomPos + equipmentPos + vec3(0.8f, 1.0f, 0.0f);
    reverseTranslate = translate(mat4(1.0f), -pivotPoint);
    rotatePivot = customRotate(mat4(1.0f), 45.0f, vec3(1.0f, 0.0f, 0.0f));
    forwardTranslate = translate(mat4(1.0f), pivotPoint);
    stair_climber_right_st1_model = forwardTranslate * rotatePivot * reverseTranslate * stair_climber_right_st1_model;

    mat4 stair_climber_top_cu1_model = translate(model, vec3(0.0f, 2.05f, -0.75f));

    mat4 stair_climber_back_cu1_model = translate(model, vec3(0.0f, 1.05f, -1.1f));

    mat4 stair_climber_front_cu1_model = translate(model, vec3(0.0f, 0.2f, 0.8f));

    mat4 stair_climber_top_cy1_model = translate(model, vec3(0.0, 2.6f, -0.75f));

    mat4 stair_climber_top_cu11_model = translate(model, vec3(0.0f, 3.1f, -0.75f));
    pivotPoint = roomPos + equipmentPos + vec3(0.0f, 3.15f, -0.75f);
    reverseTranslate = translate(mat4(1.0f), -pivotPoint);
    rotatePivot = customRotate(mat4(1.0f), -30.0f, vec3(1.0f, 0.0f, 0.0f));
    forwardTranslate = translate(mat4(1.0f), pivotPoint);
    stair_climber_top_cu11_model = forwardTranslate * rotatePivot * reverseTranslate * stair_climber_top_cu11_model;

    mat4 stair_climber_left_cy1_model = translate(model, vec3(-0.8f, 2.25f, 0.25f));
    mat4 stair_climber_right_cy1_model = translate(model, vec3(+0.8f, 2.25f, 0.25f));

    mat4 stair_climber_left_cy2_model = translate(model, vec3(-0.8f, 2.95f, 0.425f));
    stair_climber_left_cy2_model = customRotate(stair_climber_left_cy2_model, 90.0f, vec3(1.0f, 0.0f, 0.0f));
    pivotPoint = roomPos + equipmentPos + vec3(-0.8f, 2.95f, 0.225f);
    reverseTranslate = translate(mat4(1.0f), -pivotPoint);
    rotatePivot = customRotate(mat4(1.0f), 20.0f, vec3(1.0f, 0.0f, 0.0f));
    forwardTranslate = translate(mat4(1.0f), pivotPoint);
    stair_climber_left_cy2_model = forwardTranslate * rotatePivot * reverseTranslate * stair_climber_left_cy2_model;

    mat4 stair_climber_right_cy2_model = translate(model, vec3(+0.8f, 2.95f, 0.425f));
    stair_climber_right_cy2_model = customRotate(stair_climber_right_cy2_model, 90.0f, vec3(1.0f, 0.0f, 0.0f));
    pivotPoint = roomPos + equipmentPos + vec3(+0.8f, 2.95f, 0.225f);
    reverseTranslate = translate(mat4(1.0f), -pivotPoint);
    rotatePivot = customRotate(mat4(1.0f), 20.0f, vec3(1.0f, 0.0f, 0.0f));
    forwardTranslate = translate(mat4(1.0f), pivotPoint);
    stair_climber_right_cy2_model = forwardTranslate * rotatePivot * reverseTranslate * stair_climber_right_cy2_model;

    

    stair_climber_stair1.drawColor(shader, stair_climber_stair1_model);
    stair_climber_stair2.drawColor(shader, stair_climber_stair2_model);
    stair_climber_stair3.drawColor(shader, stair_climber_stair3_model);
    stair_climber_stair4.drawColor(shader, stair_climber_stair4_model);
    stair_climber_stair5.drawColor(shader, stair_climber_stair5_model);
    stair_climber_stair6.drawColor(shader, stair_climber_stair6_model);

    stair_climber_left_st1.drawColor(shader, stair_climber_left_st1_model);
    stair_climber_right_st1.drawColor(shader, stair_climber_right_st1_model);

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
    mat4 rotate_x = customRotate(mat4(1.0f), angle[0], vec3(1.0f, 0.0f, 0.0f));
    mat4 rotate_y = customRotate(mat4(1.0f), angle[1], vec3(0.0f, 1.0f, 0.0f));
    mat4 rotate_z = customRotate(mat4(1.0f), angle[2], vec3(0.0f, 0.0f, 1.0f));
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
    eliptical_machine_left_zbar1_model = customRotate(eliptical_machine_left_zbar1_model, eliptical_machine1_angle, vec3(1.0f, 0.0f, 0.0f));

    mat4 eliptical_machine_right_zbar1_model = translate(model, _translation2 + vec3(-0.2f, 0.0f, 0.0f));
    eliptical_machine_right_zbar1_model = customRotate(eliptical_machine_right_zbar1_model, eliptical_machine1_angle3, vec3(1.0f, 0.0f, 0.0f));

    mat4 eliptical_machine_left_cy1_model = translate(model, vec3(-0.05f, 0.0f, 0.55f) + vec3(0.2f, 0.0f, 0.0f));
    eliptical_machine_left_cy1_model = customRotate(eliptical_machine_left_cy1_model, 1.0f * eliptical_machine1_idx, vec3(1.0f, 0.0f, 0.0f));
    eliptical_machine_left_cy1_model = customRotate(eliptical_machine_left_cy1_model, 90.0f, vec3(0.0f, 0.0f, 1.0f));

    mat4 eliptical_machine_right_cy1_model = translate(model, vec3(-0.05f, 0.0f, 0.55f) + vec3(-0.1f, 0.0f, 0.0f));
    eliptical_machine_right_cy1_model = customRotate(eliptical_machine_right_cy1_model, 1.0f * eliptical_machine1_idx, vec3(1.0f, 0.0f, 0.0f));
    eliptical_machine_right_cy1_model = customRotate(eliptical_machine_right_cy1_model, 90.0f, vec3(0.0f, 0.0f, 1.0f));

    mat4 eliptical_machine_left_ybar1_model = translate(model, vec3(0.0f, 0.45f, -0.5f) + vec3(0.2f, 0.0f, 0.0f));
    eliptical_machine_left_ybar1_model = customRotate(eliptical_machine_left_ybar1_model, eliptical_machine1_angle2, vec3(1.0f, 0.0f, 0.0f));

    mat4 eliptical_machine_right_ybar1_model = translate(model, vec3(0.0f, 0.45f, -0.5f) + vec3(-0.2f, 0.0f, 0.0f));
    eliptical_machine_right_ybar1_model = customRotate(eliptical_machine_right_ybar1_model, -eliptical_machine1_angle2, vec3(1.0f, 0.0f, 0.0f));

    mat4 eliptical_machine_mid_cyz1_model = translate(model, vec3(0.0f, -0.25f, 0.0f));
    eliptical_machine_mid_cyz1_model = customRotate(eliptical_machine_mid_cyz1_model, 90.0f, vec3(1.0f, 0.0f, 0.0f));

    mat4 eliptical_machine_mid_cyy1_model = translate(model, vec3(0.0f, 0.25f, -0.5f));
    mat4 eliptical_machine_mid_cyy2_model = translate(model, vec3(0.0f, -0.125f, 0.55f));

    mat4 eliptical_machine_mid_cyx1_model = translate(model, vec3(0.0f, -0.25f, -0.6f));
    eliptical_machine_mid_cyx1_model = customRotate(eliptical_machine_mid_cyx1_model, 90.0f, vec3(0.0f, 0.0f, 1.0f));

    mat4 eliptical_machine_mid_cyx2_model = translate(model, vec3(0.0f, -0.25f, 0.6f));
    eliptical_machine_mid_cyx2_model = customRotate(eliptical_machine_mid_cyx2_model, 90.0f, vec3(0.0f, 0.0f, 1.0f));

    mat4 eliptical_machine_mid_cyx3_model = translate(model, vec3(0.0f, 0.0f, 0.55f));
    eliptical_machine_mid_cyx3_model = customRotate(eliptical_machine_mid_cyx3_model, 90.0f, vec3(0.0f, 0.0f, 1.0f));

    mat4 eliptical_machine_mid_cyx4_model = translate(model, vec3(0.0f, 0.45f, -0.5f));
    eliptical_machine_mid_cyx4_model = customRotate(eliptical_machine_mid_cyx4_model, 90.0f, vec3(0.0f, 0.0f, 1.0f));

    mat4 eliptical_machine_left_xbar1_model = translate(model, _translation + vec3(0.2f, 0.0f, 0.0f));
    eliptical_machine_left_xbar1_model = customRotate(eliptical_machine_left_xbar1_model, eliptical_machine1_angle, vec3(1.0f, 0.0f, 0.0f));

    mat4 eliptical_machine_right_xbar1_model = translate(model, _translation2 + vec3(-0.2f, 0.0f, 0.0f));
    eliptical_machine_right_xbar1_model = customRotate(eliptical_machine_right_xbar1_model, eliptical_machine1_angle3, vec3(1.0f, 0.0f, 0.0f));

    mat4 eliptical_machine_mid_board_model = translate(model, vec3(0.0f, 0.76f, -0.5f));
    eliptical_machine_mid_board_model = customRotate(eliptical_machine_mid_board_model, 45.0f, vec3(1.0f, 0.0f, 0.0f));

    eliptical_machine_left_zbar1.drawColor(shader, eliptical_machine_left_zbar1_model);
    eliptical_machine_right_zbar1.drawColor(shader, eliptical_machine_right_zbar1_model);
    eliptical_machine_left_cy1.drawColor(shader, eliptical_machine_left_cy1_model);
    eliptical_machine_right_cy1.drawColor(shader, eliptical_machine_right_cy1_model);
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



