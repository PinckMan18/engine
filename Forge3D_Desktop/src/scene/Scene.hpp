#pragma once
#include <glm/glm.hpp>
#include <string>
#include <vector>
#include <string>

namespace forge {
struct Entity {
    std::string name;
    glm::vec3 position{0.0f};
    glm::vec3 rotation{0.0f};
    glm::vec3 scale{1.0f};
    glm::vec3 color{0.35f, 0.62f, 0.95f};
    bool visible = true;
};
class Scene {
public:
    Scene();
    void update(float dt);
    bool save(const std::string& path) const;
    bool load(const std::string& path);
    std::vector<Entity>& entities() { return m_entities; }
    const std::vector<Entity>& entities() const { return m_entities; }
private:
    std::vector<Entity> m_entities;
};
}
