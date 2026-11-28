#include <glc2d.h>
#include <Windows.h>
#include <filesystem>
#include <algorithm>
#include <system_error>
#include "Game.h"
#include "GameConfig.h"
#include "GameText.h"

#if defined(_DEBUG)
#if defined(_M_X64)
#pragma comment(lib, "glc2d_x64_debug.lib")
#elif defined(_M_IX86)
#pragma comment(lib, "glc2d_win32_debug.lib")
#endif
#else
#if defined(_M_X64)
#pragma comment(lib, "glc2d_x64_release.lib")
#elif defined(_M_IX86)
#pragma comment(lib, "glc2d_win32_release.lib")
#endif
#endif

namespace
{
    Game* gameInstance = nullptr;

    bool SetResourceWorkingDirectory()
    {
        namespace fs = std::filesystem;
        wchar_t executable[MAX_PATH] = {};
        const DWORD length = GetModuleFileNameW(nullptr, executable, MAX_PATH);
        if (length == 0 || length >= MAX_PATH)
            return false;

        fs::path directory = fs::path(executable).parent_path();
        for (int depth = 0; depth < 10; ++depth)
        {
            if (fs::exists(directory / "resource" / "background.png") &&
                fs::exists(directory / "resource" / "player.png"))
            {
                std::error_code error;
                fs::current_path(directory, error);
                return !error;
            }
            if (directory == directory.root_path())
                break;
            directory = directory.parent_path();
        }
        return false;
    }

    int FrameMove()
    {
        static long long previous = g2_TimeGetTime();
        const long long now = g2_TimeGetTime();
        const float deltaTime = std::clamp(
            static_cast<float>(now - previous) / 1000.0f,
            0.0f, 0.05f);
        previous = now;

        if (gameInstance != nullptr)
            gameInstance->Update(deltaTime);
        return 0;
    }

    int RenderFrame()
    {
        if (gameInstance != nullptr)
            gameInstance->Render();
        return 0;
    }
}

int main()
{
    if (!SetResourceWorkingDirectory())
    {
        MessageBoxW(nullptr, L"리소스 폴더를 찾을 수 없습니다.", L"갤러그", MB_OK | MB_ICONERROR);
        return 1;
    }

    if (g2_InitSdk() < 0)
        return 2;

    g2_SetFrameMove(FrameMove);
    g2_SetRender(RenderFrame);
    g2_SetClearColor(0xFF000020);

    const std::string windowTitle = ToGameText(L"갤러그");
    if (g2_CreateWin(40, 40, static_cast<int>(GAME_WIDTH),
        static_cast<int>(GAME_HEIGHT), windowTitle.c_str(), true, 0.47f) < 0)
        return 3;

    Game game;
    if (!game.Init())
    {
        MessageBoxW(nullptr, L"게임 이미지를 불러올 수 없습니다.", L"갤러그", MB_OK | MB_ICONERROR);
        game.Release();
        g2_DestroyWin();
        return 4;
    }

    gameInstance = &game;
    g2_Run();
    gameInstance = nullptr;
    game.Release();
    g2_DestroyWin();
    return 0;
}
