# Forge3D Desktop Editor 0.2.0

A Windows/Linux desktop editor shell for a custom C++20 + OpenGL 3.3 game engine.

## Windows: build the actual GUI .exe

Install Visual Studio 2022 with **Desktop development with C++** (MSVC, Windows SDK, CMake tools) and Git.

Open PowerShell in this folder:

```powershell
# If you already configured this folder with another generator, remove its cache:
Remove-Item -Recurse -Force build -ErrorAction SilentlyContinue

cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

Launch the app:

```powershell
.\build\bin\Release\Forge3D.exe
```

This is built with the Windows GUI subsystem, so it launches as a normal desktop application without a console window. Startup errors are shown in a Windows message box.

## Package a distributable ZIP

```powershell
cpack --config build\CPackConfig.cmake -C Release
```

The generated package is a ZIP containing the application executable. For a self-contained release, bundle any required runtime DLLs or build with the MSVC runtime statically after reviewing dependency licensing and deployment requirements.


## Build a Windows installer without compiling on your PC

This repository includes a GitHub Actions workflow at `.github/workflows/windows-installer.yml`. It builds Forge3D on a hosted Windows runner and creates an Inno Setup installer. You do not need Visual Studio or a C++ compiler installed locally.

1. Create a GitHub repository and upload/push this project folder.
2. Open the repository's **Actions** tab.
3. Select **Build Forge3D Windows installer** and click **Run workflow**.
4. When the run finishes, open it and download the `Forge3D-Windows-x64` artifact. It contains `Forge3D-Setup-0.2.0-x64.exe` and the portable `Forge3D.exe`.
5. Run the installer on your Windows 10/11 64-bit PC.

You can also create a version tag such as `v0.2.0` and push it; the workflow will build the installer and attach it to a GitHub Release.

Note: the first cloud build downloads the project's pinned third-party dependencies. The app requires a graphics driver supporting OpenGL 3.3.

## Linux

```bash
cmake -S . -B build
cmake --build build -j
./build/bin/Forge3D
```

## Current desktop features

- Native desktop window and OpenGL rendering
- Dockable ImGui editor panels
- File menu: New Scene, Open Scene, Save Scene, Exit
- Native Windows open/save dialogs for `.forge` scene files
- Scene hierarchy, object inspector, object creation/deletion
- Camera controls and renderer statistics
- CMake install/CPack packaging configuration

## Controls

- Hold right mouse button: capture mouse
- WASD: fly camera
- Space / Left Ctrl: up / down
- Shift: faster movement
- Escape: close

## Dependencies

CMake FetchContent downloads GLFW 3.4, GLM 1.0.1, GLAD 2.0.8 and Dear ImGui docking branch on first configure. Internet is needed for that initial download.
