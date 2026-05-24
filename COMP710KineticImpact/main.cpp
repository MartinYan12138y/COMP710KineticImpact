#include <GL/glew.h>
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>
#include <fmod.hpp>
#include "imgui.h"
#include "imgui_impl_sdl2.h"
#include "imgui_impl_opengl3.h"
#include "backends/imgui_impl_sdl2.h"
#include "backends/imgui_impl_opengl3.h"

int main(int argc, char* argv[]) {
    // 初始化 SDL 测试
    SDL_Init(SDL_INIT_VIDEO);

    // ImGui 上电测试
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    // FMOD 上电测试
    FMOD::System* fmodSystem = nullptr;
    FMOD::System_Create(&fmodSystem);

    return 0;
}