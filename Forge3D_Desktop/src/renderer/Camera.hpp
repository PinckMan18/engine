#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>

namespace forge {
class Camera {
public:
    glm::vec3 position{0.0f, 1.2f, 5.0f};
    float yaw = -90.0f;
    float pitch = -8.0f;
    float fov = 60.0f;

    glm::mat4 view() const { return glm::lookAt(position, position + forward(), {0, 1, 0}); }
    glm::mat4 projection(float aspect) const {
        return glm::perspective(glm::radians(fov), aspect, 0.1f, 500.0f);
    }
    glm::vec3 forward() const {
        glm::vec3 f;
        f.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
        f.y = sin(glm::radians(pitch));
        f.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
        return glm::normalize(f);
    }
    void moveForward(float dt) { position += forward() * speed * dt; }
    void moveRight(float dt) { position += glm::normalize(glm::cross(forward(), glm::vec3(0,1,0))) * speed * dt; }
    void moveUp(float dt) { position.y += speed * dt; }
    void setSpeed(float value) { speed = value; }
    void resetMouse() { firstMouse = true; }
    void mouse(float x, float y) {
        if (firstMouse) { lastX = x; lastY = y; firstMouse = false; }
        float dx = x - lastX, dy = lastY - y;
        lastX = x; lastY = y;
        yaw += dx * sensitivity;
        pitch = std::clamp(pitch + dy * sensitivity, -89.0f, 89.0f);
    }
private:
    float speed = 3.5f, sensitivity = 0.10f;
    float lastX = 0, lastY = 0;
    bool firstMouse = true;
};
}
