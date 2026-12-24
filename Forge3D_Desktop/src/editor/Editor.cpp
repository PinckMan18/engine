#include "editor/Editor.hpp"
#include "renderer/Renderer.hpp"
#include "scene/Scene.hpp"
#include <GLFW/glfw3.h>
#include <glad/gl.h>
#include <string>
#ifdef _WIN32
#include <windows.h>
#include <commdlg.h>
#endif
#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>

namespace forge {
static void showSceneError(const char* message) {
#ifdef _WIN32
    MessageBoxA(nullptr, message, "Forge3D", MB_OK | MB_ICONWARNING);
#else
    (void)message;
#endif
}

static std::string sceneDialog(bool save) {
#ifdef _WIN32
    char file[MAX_PATH] = "Scene.forge";
    OPENFILENAMEA ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.lpstrFile = file;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrFilter = "Forge3D Scene (*.forge)\0*.forge\0All Files (*.*)\0*.*\0";
    ofn.nFilterIndex = 1;
    ofn.Flags = OFN_PATHMUSTEXIST | (save ? OFN_OVERWRITEPROMPT : OFN_FILEMUSTEXIST);
    if (save ? GetSaveFileNameA(&ofn) : GetOpenFileNameA(&ofn)) return file;
#endif
    return {};
}

Editor::Editor(GLFWwindow* window) {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();
    ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
}
Editor::~Editor() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}
void Editor::beginFrame() {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}
void Editor::draw(Scene& scene, Renderer& renderer, float dt) {
    ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport());

    if (ImGui::BeginMainMenuBar()) {
        if (ImGui::BeginMenu("File")) {
            if (ImGui::MenuItem("New Scene")) scene = Scene();
            if (ImGui::MenuItem("Open Scene...")) {
                const auto path = sceneDialog(false);
                if (!path.empty() && !scene.load(path)) {
                    showSceneError("Could not load this scene file.");
                }
            }
            if (ImGui::MenuItem("Save Scene...")) {
                const auto path = sceneDialog(true);
                if (!path.empty() && !scene.save(path)) {
                    showSceneError("Could not save this scene file.");
                }
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Exit")) glfwSetWindowShouldClose(glfwGetCurrentContext(), GLFW_TRUE);
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Window")) {
            ImGui::MenuItem("Demo Window", nullptr, &m_showDemo);
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Help")) {
            ImGui::TextDisabled("Forge3D 0.2.0");
            ImGui::TextDisabled("C++20 / OpenGL 3.3");
            ImGui::EndMenu();
        }
        ImGui::EndMainMenuBar();
    }

    ImGui::Begin("Toolbar");
    ImGui::TextUnformatted("FORGE3D");
    ImGui::SameLine();
    ImGui::TextDisabled("| Scene Editor");
    ImGui::SameLine();
    ImGui::SetCursorPosX(ImGui::GetWindowWidth() - 190.0f);
    if (ImGui::Button(" + Cube ")) {
        scene.entities().push_back({"Cube " + std::to_string(scene.entities().size()+1),
            {0,0,0}, {0,0,0}, {0.5f,0.5f,0.5f}, {0.35f,0.68f,0.95f}});
    }
    ImGui::SameLine();
    if (ImGui::Button("Save")) {
        const auto path = sceneDialog(true);
        if (!path.empty()) scene.save(path);
    }
    ImGui::End();

    ImGui::Begin("Scene Hierarchy");
    static int selected = 0;
    for (int i=0; i<static_cast<int>(scene.entities().size()); ++i) {
        if (ImGui::Selectable(scene.entities()[i].name.c_str(), selected == i)) selected = i;
    }
    if (ImGui::Button("Add Cube")) {
        scene.entities().push_back({"Cube " + std::to_string(scene.entities().size()+1),
            {0,0,0}, {0,0,0}, {0.5f,0.5f,0.5f}, {0.35f,0.68f,0.95f}});
        selected = static_cast<int>(scene.entities().size()) - 1;
    }
    ImGui::End();

    ImGui::Begin("Inspector");
    if (!scene.entities().empty() && selected >= 0 && selected < static_cast<int>(scene.entities().size())) {
        auto& e = scene.entities()[selected];
        ImGui::Text("%s", e.name.c_str());
        ImGui::Separator();
        ImGui::DragFloat3("Position", &e.position.x, 0.05f);
        ImGui::DragFloat3("Rotation", &e.rotation.x, 0.02f);
        ImGui::DragFloat3("Scale", &e.scale.x, 0.02f, 0.01f, 100.0f);
        ImGui::ColorEdit3("Color", &e.color.x);
        ImGui::Checkbox("Visible", &e.visible);
        if (ImGui::Button("Delete Entity")) {
            scene.entities().erase(scene.entities().begin() + selected);
            selected = 0;
        }
    } else {
        ImGui::TextDisabled("Select an object in the hierarchy.");
    }
    ImGui::End();

    ImGui::Begin("Stats");
    ImGui::Text("Forge3D 0.2.0");
    ImGui::Text("Frame: %.2f ms", dt * 1000.0f);
    ImGui::Text("FPS: %.0f", dt > 0 ? 1.0f/dt : 0.0f);
    ImGui::Text("Entities: %zu", scene.entities().size());
    ImGui::Text("Renderer: %s", reinterpret_cast<const char*>(glGetString(GL_RENDERER)));
    ImGui::End();

    ImGui::Begin("Camera");
    auto& c = renderer.camera();
    ImGui::DragFloat3("Position", &c.position.x, 0.05f);
    ImGui::SliderFloat("FOV", &c.fov, 25.0f, 100.0f);
    ImGui::Text("Hold RMB + WASD to fly");
    ImGui::End();

    if (m_showDemo) ImGui::ShowDemoWindow(&m_showDemo);
}
void Editor::endFrame() {
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}
}
