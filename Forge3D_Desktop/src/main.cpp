#include "core/Application.hpp"
#include <exception>
#include <iostream>

#ifdef _WIN32
#include <windows.h>
int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int) {
    try {
        forge::Application app;
        return app.run();
    } catch (const std::exception& e) {
        MessageBoxA(nullptr, e.what(), "Forge3D startup error", MB_OK | MB_ICONERROR);
        return 1;
    }
}
#else
int main() {
    try {
        forge::Application app;
        return app.run();
    } catch (const std::exception& e) {
        std::cerr << "Forge3D startup error: " << e.what() << '\n';
        return 1;
    }
}
#endif
