#include "scene/Scene.hpp"
#include <cmath>
#include <fstream>
#include <iomanip>

namespace forge {
Scene::Scene() {
    m_entities.push_back({"Cube", {0,0,0}, {0,0,0}, {0.8f,0.8f,0.8f}, {0.20f,0.62f,0.92f}});
    m_entities.push_back({"Satellite", {2.2f,0.2f,0}, {0,0,0}, {0.35f,0.35f,0.35f}, {0.95f,0.52f,0.20f}});
}
void Scene::update(float dt) {
    if (!m_entities.empty()) m_entities[0].rotation.y += dt * 0.55f;
}
}


namespace forge {
bool Scene::save(const std::string& path) const {
    std::ofstream out(path);
    if (!out) return false;
    out << "FORGE3D_SCENE 1\n" << std::setprecision(7);
    for (const auto& e : m_entities) {
        out << std::quoted(e.name) << ' '
            << e.position.x << ' ' << e.position.y << ' ' << e.position.z << ' '
            << e.rotation.x << ' ' << e.rotation.y << ' ' << e.rotation.z << ' '
            << e.scale.x << ' ' << e.scale.y << ' ' << e.scale.z << ' '
            << e.color.r << ' ' << e.color.g << ' ' << e.color.b << ' '
            << e.visible << '\n';
    }
    return static_cast<bool>(out);
}
bool Scene::load(const std::string& path) {
    std::ifstream in(path);
    if (!in) return false;
    std::string magic;
    int version = 0;
    if (!(in >> magic >> version) || magic != "FORGE3D_SCENE" || version != 1) return false;
    std::vector<Entity> loaded;
    Entity e;
    while (in >> std::quoted(e.name)
              >> e.position.x >> e.position.y >> e.position.z
              >> e.rotation.x >> e.rotation.y >> e.rotation.z
              >> e.scale.x >> e.scale.y >> e.scale.z
              >> e.color.r >> e.color.g >> e.color.b >> e.visible) {
        loaded.push_back(e);
    }
    if (!in.eof()) return false;
    m_entities = std::move(loaded);
    return true;
}
}
