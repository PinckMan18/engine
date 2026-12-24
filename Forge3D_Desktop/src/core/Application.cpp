#include "core/Application.hpp"
#include "editor/Editor.hpp"
#include "renderer/Renderer.hpp"
#include "scene/Scene.hpp"

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <stdexcept>
#include <memory>

namespace forge {
static void glfwError(int code, const char* description) {
    std::cerr << "[GLFW] " << code << ": " << description << '\n';
}

Application::Application() {
    glfwSetErrorCallback(glfwError);
    if (!glfwInit()) throw std::runtime_error("Failed to initialize GLFW");

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif
    m_window = glfwCreateWindow(1440, 900, "Forge3D Editor", nullptr, nullptr);
    if (!m_window) {
        glfwTerminate();
        throw std::runtime_error("Failed to create OpenGL window");
    }

    glfwMakeContextCurrent(m_window);
    glfwSwapInterval(1);

    if (!gladLoadGL(glfwGetProcAddress)) {
        glfwDestroyWindow(m_window);
        glfwTerminate();
        throw std::runtime_error("Failed to load OpenGL functions");
    }

    std::cout << "Forge3D | OpenGL " << glGetString(GL_VERSION) << '\n';
    m_renderer = std::make_unique<Renderer>();
    m_scene = std::make_unique<Scene>();
    m_editor = std::make_unique<Editor>(m_window);
}

Application::~Application() {
    m_editor.reset();
    m_renderer.reset();
    m_scene.reset();
    if (m_window) glfwDestroyWindow(m_window);
    glfwTerminate();
}

void Application::processInput(float dt) {
    if (glfwGetKey(m_window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(m_window, GLFW_TRUE);

    const bool rightMouse = glfwGetMouseButton(m_window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS;
    if (rightMouse != m_mouseCaptured) {
        m_mouseCaptured = rightMouse;
        glfwSetInputMode(m_window, GLFW_CURSOR,
                         m_mouseCaptured ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
        m_renderer->camera().resetMouse();
    }

    if (m_mouseCaptured) {
        auto& camera = m_renderer->camera();
        double mouseX = 0.0, mouseY = 0.0;
        glfwGetCursorPos(m_window, &mouseX, &mouseY);
        camera.mouse(static_cast<float>(mouseX), static_cast<float>(mouseY));
        if (glfwGetKey(m_window, GLFW_KEY_W) == GLFW_PRESS) camera.moveForward(dt);
        if (glfwGetKey(m_window, GLFW_KEY_S) == GLFW_PRESS) camera.moveForward(-dt);
        if (glfwGetKey(m_window, GLFW_KEY_A) == GLFW_PRESS) camera.moveRight(-dt);
        if (glfwGetKey(m_window, GLFW_KEY_D) == GLFW_PRESS) camera.moveRight(dt);
        if (glfwGetKey(m_window, GLFW_KEY_SPACE) == GLFW_PRESS) camera.moveUp(dt);
        if (glfwGetKey(m_window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS) camera.moveUp(-dt);
        if (glfwGetKey(m_window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) camera.setSpeed(8.0f);
        else camera.setSpeed(3.5f);
    }
}

int Application::run() {
    while (!glfwWindowShouldClose(m_window)) {
        const float now = static_cast<float>(glfwGetTime());
        const float dt = now - m_lastFrame;
        m_lastFrame = now;

        glfwPollEvents();
        processInput(dt);

        int width = 0, height = 0;
        glfwGetFramebufferSize(m_window, &width, &height);
        m_renderer->beginFrame(width, height);
        m_scene->update(dt);
        m_renderer->render(*m_scene);
        m_editor->beginFrame();
        m_editor->draw(*m_scene, *m_renderer, dt);
        m_editor->endFrame();

        glfwSwapBuffers(m_window);
    }
    return 0;
}
}
