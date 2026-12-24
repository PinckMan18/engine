#pragma once
#include <memory>

struct GLFWwindow;

namespace forge {
class Renderer;
class Editor;
class Scene;

class Application {
public:
    Application();
    ~Application();
    int run();

private:
    void processInput(float deltaSeconds);

    GLFWwindow* m_window = nullptr;
    std::unique_ptr<Renderer> m_renderer;
    std::unique_ptr<Editor> m_editor;
    std::unique_ptr<Scene> m_scene;
    float m_lastFrame = 0.0f;
    bool m_mouseCaptured = false;
};
}
