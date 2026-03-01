#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include <cmath>
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm> 


float posX = 0.0f, posY = 0.0f;
float angle = 0.0f;
float scaleS = 0.5f; 
bool wireframe = true;


float radarAngle = 0.0f;
float doorOffset = 0.0f; 

void resetState() {
    posX = 0.0f;
    posY = 0.0f;
    angle = 0.0f;
    scaleS = 0.5f;
    radarAngle = 0.0f;
    doorOffset = 0.0f;
}

void printInstructions() {
   
    std::cout << "       FISHING BOAT CONTROLS            " << std::endl;
    std::cout << " WASD      : Move Ship" << std::endl;
    std::cout << " Q / E     : Rotate Ship" << std::endl;
    std::cout << " + / -     : Scale Up/Down" << std::endl;
    std::cout << " R / F     : Spin Radar" << std::endl;
    std::cout << " Z / X     : Slide Cabin Door" << std::endl;
    std::cout << " P         : RESET POSITION" << std::endl;
    std::cout << " ESC       : Exit" << std::endl;
   
}


unsigned int loadShader(const char* vp, const char* fp) {
    std::ifstream vFile(vp), fFile(fp);
    std::stringstream vBuf, fBuf;
    vBuf << vFile.rdbuf(); fBuf << fFile.rdbuf();
    std::string vCode = vBuf.str(); std::string fCode = fBuf.str();
    const char* vSrc = vCode.c_str(); const char* fSrc = fCode.c_str();

    unsigned int vShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vShader, 1, &vSrc, NULL); glCompileShader(vShader);
    unsigned int fShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fShader, 1, &fSrc, NULL); glCompileShader(fShader);

    unsigned int prog = glCreateProgram();
    glAttachShader(prog, vShader); glAttachShader(prog, fShader);
    glLinkProgram(prog);
    glDeleteShader(vShader); glDeleteShader(fShader);
    return prog;
}

unsigned int quadVAO, circleVAO, triangleVAO;
unsigned int quadVertexCount, circleVertexCount, triangleVertexCount;

void initPrimitives() {
    // QUAD (Centered)
    float quadVerts[] = {
        -0.5f, -0.5f,   0.5f, -0.5f,   0.5f,  0.5f,
         0.5f,  0.5f,  -0.5f,  0.5f,  -0.5f, -0.5f
    };
    quadVertexCount = 6;
    unsigned int VBO;
    glGenVertexArrays(1, &quadVAO); glGenBuffers(1, &VBO);
    glBindVertexArray(quadVAO); glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quadVerts), quadVerts, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // CIRCLE
    std::vector<float> circleVerts;
    int segments = 32;
    for (int i = 0; i < segments; i++) {
        float theta1 = (2.0f * 3.14159f * i) / segments;
        float theta2 = (2.0f * 3.14159f * (i + 1)) / segments;
        circleVerts.push_back(0.0f); circleVerts.push_back(0.0f);
        circleVerts.push_back(cos(theta1) * 0.5f); circleVerts.push_back(sin(theta1) * 0.5f);
        circleVerts.push_back(cos(theta2) * 0.5f); circleVerts.push_back(sin(theta2) * 0.5f);
    }
    circleVertexCount = segments * 3;
    glGenVertexArrays(1, &circleVAO); glGenBuffers(1, &VBO);
    glBindVertexArray(circleVAO); glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, circleVerts.size() * sizeof(float), circleVerts.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // TRIANGLE
    float triVerts[] = { -0.5f, -0.5f, 0.5f, -0.5f, 0.5f, 0.5f };
    triangleVertexCount = 3;
    glGenVertexArrays(1, &triangleVAO); glGenBuffers(1, &VBO);
    glBindVertexArray(triangleVAO); glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(triVerts), triVerts, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
}

void drawShape(unsigned int shader, unsigned int VAO, int count, glm::mat4 transform, float r, float g, float b) {
    glUseProgram(shader);
    glUniformMatrix4fv(glGetUniformLocation(shader, "transform"), 1, GL_FALSE, glm::value_ptr(transform));
    glUniform3f(glGetUniformLocation(shader, "color"), r, g, b);
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, count);
}


void drawShip(unsigned int shader, glm::mat4 globalModel) {

    
    float hullR = 0.0f, hullG = 0.15f, hullB = 0.3f; // Dark Navy
    float trimR = 0.92f, trimG = 0.92f, trimB = 0.88f; // Off White
    
    float cabR = 0.9f, cabG = 0.85f, cabB = 0.78f; // Beige/Cream
    float strR = 0.9f, strG = 0.4f, strB = 0.2f;   // Orange Stripe
    float winR = 0.2f, winG = 0.2f, winB = 0.2f;   // Dark Grey Window
    
    float woodR = 0.6f, woodG = 0.7f, woodB = 0.8f; // Light Blue/Grey(Crates)
    float mastR = 0.6f, mastG = 0.6f, mastB = 0.65f; // Metal Grey

    
    glm::mat4 hullM = glm::translate(globalModel, glm::vec3(0.22f, -0.2f, 0.0f));
    drawShape(shader, quadVAO, quadVertexCount, glm::scale(hullM, glm::vec3(1.65f, 0.4f, 1.0f)), hullR, hullG, hullB);

    glm::mat4 bowM = glm::translate(globalModel, glm::vec3(-0.85f, -0.1f, 0.0f));

    drawShape(shader, triangleVAO, triangleVertexCount,
        glm::rotate(bowM, glm::radians(90.0f), glm::vec3(0, 0, 1)) * glm::scale(glm::mat4(1), glm::vec3(0.6f, 0.5f, 1)),
        hullR, hullG, hullB);

    
    glm::mat4 trimM = glm::translate(globalModel, glm::vec3(0.22f, 0.05f, 0.0f));
    drawShape(shader, quadVAO, quadVertexCount, glm::scale(trimM, glm::vec3(1.65f, 0.1f, 1.0f)), trimR, trimG, trimB);



    
    glm::mat4 cabinBase = glm::translate(globalModel, glm::vec3(0.3f, 0.35f, 0.0f));

    
    drawShape(shader, quadVAO, quadVertexCount, glm::scale(cabinBase, glm::vec3(0.7f, 0.5f, 1.0f)), cabR, cabG, cabB);

    
    glm::mat4 stripeM = glm::translate(cabinBase, glm::vec3(0.0f, -0.2f, 0.0f));
    drawShape(shader, quadVAO, quadVertexCount, glm::scale(stripeM, glm::vec3(0.7f, 0.1f, 1.0f)), strR, strG, strB);

    
    glm::mat4 roofM = glm::translate(cabinBase, glm::vec3(0.0f, 0.27f, 0.0f));
    drawShape(shader, quadVAO, quadVertexCount, glm::scale(roofM, glm::vec3(0.85f, 0.05f, 1.0f)), cabR - 0.1f, cabG - 0.1f, cabB - 0.1f);

    
    glm::mat4 win1 = glm::translate(cabinBase, glm::vec3(-0.2f, 0.1f, 0.0f));
    drawShape(shader, quadVAO, quadVertexCount, glm::scale(win1, glm::vec3(0.15f, 0.2f, 1.0f)), winR, winG, winB);

    glm::mat4 win2 = glm::translate(cabinBase, glm::vec3(0.25f, 0.1f, 0.0f));
    drawShape(shader, quadVAO, quadVertexCount, glm::scale(win2, glm::vec3(0.15f, 0.2f, 1.0f)), winR, winG, winB);


    glm::mat4 doorM = glm::translate(cabinBase, glm::vec3(0.02f + doorOffset, -0.05f, 0.0f));
    
    drawShape(shader, quadVAO, quadVertexCount, glm::scale(doorM, glm::vec3(0.2f, 0.35f, 1.0f)), 0.7f, 0.7f, 0.7f);
    
    drawShape(shader, circleVAO, circleVertexCount, glm::translate(doorM, glm::vec3(0.06f, 0.0f, 0.0f)) * glm::scale(glm::mat4(1), glm::vec3(0.03f, 0.03f, 1)), 0.2f, 0.2f, 0.2f);



    glm::mat4 mast1 = glm::translate(globalModel, glm::vec3(-0.5f, 0.6f, 0.0f));
    
    drawShape(shader, quadVAO, quadVertexCount, glm::scale(mast1, glm::vec3(0.05f, 1.2f, 1.0f)), mastR, mastG, mastB);

    drawShape(shader, circleVAO, circleVertexCount, glm::translate(mast1, glm::vec3(0, 0.6f, 0)) * glm::scale(glm::mat4(1), glm::vec3(0.08f, 0.08f, 1)), 0.2f, 0.2f, 0.2f);


    glm::mat4 mast2 = glm::translate(globalModel, glm::vec3(0.55f, 0.75f, 0.0f));
    drawShape(shader, quadVAO, quadVertexCount, glm::scale(mast2, glm::vec3(0.04f, 0.4f, 1.0f)), mastR, mastG, mastB);


    glm::mat4 crossbar = glm::translate(mast2, glm::vec3(0.0f, 0.1f, 0.0f));
    drawShape(shader, quadVAO, quadVertexCount, glm::scale(crossbar, glm::vec3(0.3f, 0.04f, 1.0f)), mastR, mastG, mastB);


    glm::mat4 radarM = glm::translate(mast2, glm::vec3(0.0f, 0.2f, 0.0f));
    drawShape(shader, quadVAO, quadVertexCount, glm::rotate(radarM, glm::radians(radarAngle), glm::vec3(0, 0, 1)) * glm::scale(glm::mat4(1), glm::vec3(0.4f, 0.03f, 1)), 0.2f, 0.8f, 0.2f);



    glm::mat4 buoy1 = glm::translate(globalModel, glm::vec3(-0.1f, 0.0f, 0.0f));

    drawShape(shader, circleVAO, circleVertexCount, buoy1 * glm::scale(glm::mat4(1), glm::vec3(0.15f, 0.15f, 1)), strR, strG, strB);

    drawShape(shader, circleVAO, circleVertexCount, buoy1 * glm::scale(glm::mat4(1), glm::vec3(0.08f, 0.08f, 1)), trimR, trimG, trimB);

    glm::mat4 buoy2 = glm::translate(globalModel, glm::vec3(0.1f, 0.0f, 0.0f));
    drawShape(shader, circleVAO, circleVertexCount, buoy2 * glm::scale(glm::mat4(1), glm::vec3(0.15f, 0.15f, 1)), strR, strG, strB);
    drawShape(shader, circleVAO, circleVertexCount, buoy2 * glm::scale(glm::mat4(1), glm::vec3(0.08f, 0.08f, 1)), trimR, trimG, trimB);


    glm::mat4 crateM = glm::translate(globalModel, glm::vec3(0.8f, 0.17f, 0.0f));
    drawShape(shader, quadVAO, quadVertexCount, glm::scale(crateM, glm::vec3(0.2f, 0.15f, 1.0f)), woodR, woodG, woodB);

    drawShape(shader, quadVAO, quadVertexCount, glm::translate(crateM, glm::vec3(0, 0.08f, 0)) * glm::scale(glm::mat4(1), glm::vec3(0.22f, 0.03f, 1.0f)), 0.3f, 0.4f, 0.5f);

   }
void input(GLFWwindow* w) {
    if (glfwGetKey(w, GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(w, true);

    if (glfwGetKey(w, GLFW_KEY_W)) posY += 0.005f;
    if (glfwGetKey(w, GLFW_KEY_S)) posY -= 0.005f;
    if (glfwGetKey(w, GLFW_KEY_A)) posX -= 0.005f;
    if (glfwGetKey(w, GLFW_KEY_D)) posX += 0.005f;

    if (glfwGetKey(w, GLFW_KEY_Q)) angle += 1.0f;
    if (glfwGetKey(w, GLFW_KEY_E)) angle -= 1.0f;
    if (glfwGetKey(w, GLFW_KEY_EQUAL)) scaleS += 0.01f;
    if (glfwGetKey(w, GLFW_KEY_MINUS)) scaleS -= 0.01f;
    if (scaleS < 0.1f) scaleS = 0.1f; 

    if (glfwGetKey(w, GLFW_KEY_R)) radarAngle += 5.0f;
    if (glfwGetKey(w, GLFW_KEY_F)) radarAngle -= 5.0f;

    if (glfwGetKey(w, GLFW_KEY_Z)) doorOffset += 0.005f;
    if (glfwGetKey(w, GLFW_KEY_X)) doorOffset -= 0.005f;

    if (doorOffset < 0.0f) doorOffset = 0.0f;
    if (doorOffset > 0.16f) doorOffset = 0.16f;

    if (glfwGetKey(w, GLFW_KEY_P)) resetState();

    if (glfwGetKey(w, GLFW_KEY_L) == GLFW_PRESS) {
        wireframe = true;
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    }
    if (glfwGetKey(w, GLFW_KEY_K) == GLFW_PRESS) {
        wireframe = false;
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }

}

int main() {
    if (!glfwInit()) return -1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(1000, 800, "Fishing Boat OpenGL", NULL, NULL);
    if (window == NULL) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    printInstructions();

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    initPrimitives();
    unsigned int shader = loadShader("vertex.glsl", "fragment.glsl");
    while (!glfwWindowShouldClose(window)) {
        input(window);

        glClearColor(0.53f, 0.81f, 0.92f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glm::mat4 base = glm::mat4(1.0f);
        base = glm::translate(base, glm::vec3(posX, posY, 0));
        base = glm::rotate(base, glm::radians(angle), glm::vec3(0, 0, 1));
        base = glm::scale(base, glm::vec3(scaleS));

        drawShip(shader, base);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glfwTerminate();
    return 0;
}