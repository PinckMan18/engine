#include "renderer/Renderer.hpp"
#include "renderer/Shader.hpp"
#include "scene/Scene.hpp"
#include <glad/gl.h>
#include <glm/gtc/matrix_transform.hpp>

namespace forge {
static constexpr const char* vertexShader = R"(
#version 330 core
layout(location=0) in vec3 aPosition;
layout(location=1) in vec3 aNormal;
uniform mat4 uModel, uView, uProjection;
out vec3 vNormal;
out vec3 vWorldPosition;
void main() {
    vec4 world = uModel * vec4(aPosition, 1.0);
    vWorldPosition = world.xyz;
    vNormal = mat3(transpose(inverse(uModel))) * aNormal;
    gl_Position = uProjection * uView * world;
})";

static constexpr const char* fragmentShader = R"(
#version 330 core
in vec3 vNormal;
in vec3 vWorldPosition;
out vec4 FragColor;
uniform vec3 uColor;
uniform vec3 uLightDirection;
void main() {
    vec3 n = normalize(vNormal);
    float diffuse = max(dot(n, normalize(-uLightDirection)), 0.0);
    vec3 ambient = vec3(0.18);
    vec3 lighting = ambient + vec3(0.82) * diffuse;
    FragColor = vec4(uColor * lighting, 1.0);
})";

Renderer::Renderer() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    m_shader = std::make_unique<Shader>(vertexShader, fragmentShader);
    createCube();
}
Renderer::~Renderer() { glDeleteVertexArrays(1, &m_vao); glDeleteBuffers(1, &m_vbo); }

void Renderer::createCube() {
    // 36 vertices; each vertex stores position and face normal.
    const float vertices[] = {
        // back
        -1,-1,-1, 0,0,-1,  1,1,-1, 0,0,-1,  1,-1,-1, 0,0,-1,
         1,1,-1, 0,0,-1, -1,-1,-1, 0,0,-1, -1,1,-1, 0,0,-1,
        // front
        -1,-1, 1, 0,0,1,  1,-1,1, 0,0,1,  1,1,1, 0,0,1,
         1,1,1, 0,0,1, -1,1,1, 0,0,1, -1,-1,1, 0,0,1,
        // left
        -1,1,1, -1,0,0, -1,1,-1, -1,0,0, -1,-1,-1, -1,0,0,
        -1,-1,-1, -1,0,0, -1,-1,1, -1,0,0, -1,1,1, -1,0,0,
        // right
         1,1,1, 1,0,0,  1,-1,-1, 1,0,0,  1,1,-1, 1,0,0,
         1,-1,-1, 1,0,0, 1,1,1, 1,0,0, 1,-1,1, 1,0,0,
        // bottom
        -1,-1,-1, 0,-1,0, 1,-1,-1, 0,-1,0, 1,-1,1, 0,-1,0,
         1,-1,1, 0,-1,0, -1,-1,1, 0,-1,0, -1,-1,-1, 0,-1,0,
        // top
        -1,1,-1, 0,1,0, 1,1,1, 0,1,0, 1,1,-1, 0,1,0,
         1,1,1, 0,1,0, -1,1,-1, 0,1,0, -1,1,1, 0,1,0
    };
    glGenVertexArrays(1, &m_vao); glGenBuffers(1, &m_vbo);
    glBindVertexArray(m_vao); glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float), nullptr);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float), reinterpret_cast<void*>(3*sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);
}
void Renderer::beginFrame(int width, int height) {
    m_width = width > 0 ? width : 1; m_height = height > 0 ? height : 1;
    glViewport(0, 0, m_width, m_height);
    glClearColor(0.075f, 0.085f, 0.11f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}
void Renderer::render(const Scene& scene) {
    m_shader->use();
    m_shader->setMat4("uView", m_camera.view());
    m_shader->setMat4("uProjection", m_camera.projection(static_cast<float>(m_width)/m_height));
    m_shader->setVec3("uLightDirection", {-0.5f,-1.0f,-0.3f});
    glBindVertexArray(m_vao);
    for (const auto& entity : scene.entities()) {
        if (!entity.visible) continue;
        glm::mat4 model = glm::translate(glm::mat4(1.0f), entity.position);
        model = glm::rotate(model, entity.rotation.y, {0,1,0});
        model = glm::scale(model, entity.scale);
        m_shader->setMat4("uModel", model);
        m_shader->setVec3("uColor", entity.color);
        glDrawArrays(GL_TRIANGLES, 0, 36);
    }
    glBindVertexArray(0);
}
}
