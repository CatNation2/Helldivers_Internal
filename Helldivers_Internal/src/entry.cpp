#include <future>
#include <chrono>
#include <stdio.h>

#include "entry.h"
#include "lua/luaengine.h"
#include "lua/hooks.h"
#include "helper/script.h"
#include "syscalls/ntapi.h"
#include "menu/menu.h"
#include "lua/cAPI.h"
#include "modules/esp.h"

#include "../dependencies/minhook/Hook.h"

void console()
{
    AllocConsole();
    FILE* f;
    freopen_s(&f, "CONOUT$", "w", stdout);
    freopen_s(&f, "CONIN$", "r", stdin);
    std::cout << "[+] INJECTED" << std::endl;
    
    hooks::EnableHooks();

    lua_State* L = hooks::get_game_state();
    std::string script = script::load();

    std::async(std::launch::async, [L, script]() //executes our script asyncronously
    {
        return stingray::Execute(L, script.c_str());
    });
    
    RenderLoop();

    while (!(GetAsyncKeyState(VK_INSERT) & 0x8000))
    {
        
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }

    return;
}

void entry(const HMODULE instance)
{
    console();

UNLOAD:
    std::cout << "[i] UNLOADED" << std::endl;
    stingray::Destroy();
    kiero::shutdown();
    MH_DisableHook(MH_ALL_HOOKS);
    MH_RemoveHook(MH_ALL_HOOKS);
    FreeConsole();
    FreeLibraryAndExitThread(instance, 0);
}