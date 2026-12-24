#pragma once
#include "renderer/Camera.hpp"
#include <memory>

namespace forge {
class Shader;
class Scene;
class Renderer {
public:
    Renderer();
    ~Renderer();
    void beginFrame(int width, int height);
    void render(const Scene& scene);
    Camera& camera() { return m_camera; }
    const Camera& camera() const { return m_camera; }
    float frameTimeMs() const { return m_frameMs; }
private:
    void createCube();
    unsigned int m_vao = 0, m_vbo = 0;
    std::unique_ptr<Shader> m_shader;
    Camera m_camera;
    int m_width = 1, m_height = 1;
    float m_frameMs = 0.0f;
};
}
