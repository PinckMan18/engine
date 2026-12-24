#pragma once
struct GLFWwindow;
namespace forge {
class Scene; class Renderer;
class Editor {
public:
    explicit Editor(GLFWwindow* window);
    ~Editor();
    void beginFrame();
    void draw(Scene& scene, Renderer& renderer, float dt);
    void endFrame();
private:
    bool m_showDemo = false;
};
}
