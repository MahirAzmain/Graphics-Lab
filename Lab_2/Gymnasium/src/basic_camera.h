//
//  basic_camera.h
//

#ifndef basic_camera_h
#define basic_camera_h

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class BasicCamera {
public:
    glm::vec3 eye;
    glm::vec3 lookAt, direction;
    glm::vec3 V;
    float Yaw, Pitch, Roll;
    float Zoom, MouseSensitivity, MovementSpeed;

    BasicCamera(float eyeX = 0.0, float eyeY = 1.0, float eyeZ = 3.0, float lookAtX = 0.0, float lookAtY = 0.0, float lookAtZ = 0.0, glm::vec3 viewUpVector = glm::vec3(0.0f, 1.0f, 0.0f))
    {
        eye = glm::vec3(eyeX, eyeY, eyeZ);
        lookAt = glm::vec3(lookAtX, lookAtY, lookAtZ);
        V = viewUpVector;
        Yaw = -90.0f;
        Pitch = 0.0f;
        Roll = 0.0f;
        MovementSpeed = 2.5f;
        MouseSensitivity = 0.1f;
        Zoom = 45.0;
        updateCameraVectors();
    }

    glm::mat4 createViewMatrix()
    {
        return glm::lookAt(eye, lookAt, V);
    }

    void ProcessMouseScroll(float yoffset)
    {
        Zoom -= (float)yoffset;
        if (Zoom < 1.0f) Zoom = 1.0f;
        if (Zoom > 45.0f) Zoom = 45.0f;
    }

    void ProcessMouseMovement(float xoffset, float yoffset, GLboolean constrainPitch = true)
    {
        Yaw += xoffset * MouseSensitivity;
        Pitch += yoffset * MouseSensitivity;
        if (constrainPitch)
        {
            if (Pitch > 89.0f) Pitch = 89.0f;
            if (Pitch < -89.0f) Pitch = -89.0f;
        }
        updateCameraVectors();
    }

    void ProcessKeyboardOrientation(float yawDelta, float pitchDelta, float rollDelta)
    {
        Yaw += yawDelta;
        Pitch += pitchDelta;
        Roll += rollDelta;
        if (Pitch > 89.0f) Pitch = 89.0f;
        if (Pitch < -89.0f) Pitch = -89.0f;
        updateCameraVectors();
    }

    void RefreshLookAt()
    {
        lookAt = eye + direction;
    }

private:
    void updateCameraVectors()
    {
        glm::vec3 front;
        front.x = cos(glm::radians(Yaw)) * cos(glm::radians(Pitch));
        front.y = sin(glm::radians(Pitch));
        front.z = sin(glm::radians(Yaw)) * cos(glm::radians(Pitch));
        direction = glm::normalize(front);

        glm::vec3 worldUp = glm::vec3(0.0f, 1.0f, 0.0f);
        glm::vec3 right = glm::normalize(glm::cross(direction, worldUp));

        glm::mat4 rollMat = glm::rotate(glm::mat4(1.0f), glm::radians(Roll), direction);
        V = glm::normalize(glm::vec3(rollMat * glm::vec4(glm::cross(right, direction), 0.0f)));
        lookAt = eye + direction;
    }
};

#endif
