cmake_minimum_required(VERSION 3.24)
cmake_policy(SET CMP0091 NEW)
project(Forge3D VERSION 0.2.0 LANGUAGES C CXX)

if(MSVC)
  set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)

FetchContent_Declare(glfw GIT_REPOSITORY https://github.com/glfw/glfw.git GIT_TAG 3.4)
FetchContent_Declare(glm  GIT_REPOSITORY https://github.com/g-truc/glm.git GIT_TAG 1.0.1)
FetchContent_Declare(glad GIT_REPOSITORY https://github.com/Dav1dde/glad.git GIT_TAG v2.0.8)
FetchContent_Declare(imgui GIT_REPOSITORY https://github.com/ocornut/imgui.git GIT_TAG v1.91.8-docking)

FetchContent_MakeAvailable(glfw glm)
FetchContent_GetProperties(glad)
if(NOT glad_POPULATED)
  FetchContent_Populate(glad)
  add_subdirectory(${glad_SOURCE_DIR}/cmake ${glad_BINARY_DIR})
endif()
glad_add_library(glad_gl_core_33 STATIC REPRODUCIBLE API gl:core=3.3)

FetchContent_GetProperties(imgui)
if(NOT imgui_POPULATED)
  FetchContent_Populate(imgui)
endif()

add_library(imgui STATIC
  ${imgui_SOURCE_DIR}/imgui.cpp
  ${imgui_SOURCE_DIR}/imgui_demo.cpp
  ${imgui_SOURCE_DIR}/imgui_draw.cpp
  ${imgui_SOURCE_DIR}/imgui_tables.cpp
  ${imgui_SOURCE_DIR}/imgui_widgets.cpp
  ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
  ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
)
target_include_directories(imgui PUBLIC ${imgui_SOURCE_DIR} ${imgui_SOURCE_DIR}/backends)
target_link_libraries(imgui PUBLIC glfw glad_gl_core_33)

if(WIN32)
  set(FORGE3D_WIN32_APP WIN32)
endif()

add_executable(forge3d ${FORGE3D_WIN32_APP}
  src/main.cpp
  src/core/Application.cpp
  src/renderer/Shader.cpp
  src/renderer/Renderer.cpp
  src/scene/Scene.cpp
  src/editor/Editor.cpp
)
target_include_directories(forge3d PRIVATE src)
target_link_libraries(forge3d PRIVATE glfw glm::glm glad_gl_core_33 imgui)
if(WIN32)
  target_link_libraries(forge3d PRIVATE comdlg32)
endif()
target_compile_definitions(forge3d PRIVATE GLFW_INCLUDE_NONE)

if(MSVC)
  target_compile_options(forge3d PRIVATE /W4 /permissive-)
else()
  target_compile_options(forge3d PRIVATE -Wall -Wextra -Wpedantic)
endif()


set_target_properties(forge3d PROPERTIES
  OUTPUT_NAME "Forge3D"
  VERSION ${PROJECT_VERSION}
  RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

install(TARGETS forge3d RUNTIME DESTINATION .)
set(CPACK_PACKAGE_NAME "Forge3D")
set(CPACK_PACKAGE_VENDOR "Forge3D Project")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Forge3D 3D Game Engine Editor")
if(WIN32)
  set(CPACK_GENERATOR "ZIP")
else()
  set(CPACK_GENERATOR "TGZ")
endif()
include(CPack)
