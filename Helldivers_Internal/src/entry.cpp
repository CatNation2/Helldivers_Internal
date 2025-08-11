#include <future>

#include "entry.h"
#include "lua/luaengine.h"
#include "lua/hooks.h"
#include "helper/script.h"
#include "syscalls/ntapi.h"
#include "menu/menu.h"

#include "../dependencies/minhook/Hook.h"

void test()
{
    std::cout << "testing" << std::endl;
}
void console()
{
    AllocConsole();
    FILE* f;
    freopen_s(&f, "CONOUT$", "w", stdout);
    freopen_s(&f, "CONIN$", "r", stdin);
    std::cout << "[+] INJECTED\n" << std::endl;

    hooks::EnableHooks();

    lua_State* L = hooks::get_game_state();

    std::string script = script::load();

    std::async(std::launch::async, [L, script]() 
    {
        return stingray::Execute(L, script.c_str());
    });

    RenderLoop();

    return;
}

void entry(const HMODULE instance)
{
    console();

    while (!(GetAsyncKeyState(VK_INSERT) & 0x8000))
        std::this_thread::sleep_for(std::chrono::milliseconds(200));

UNLOAD:
    std::cout << "[i] UNLOADED" << std::endl;
    kiero::shutdown();
    MH_DisableHook(MH_ALL_HOOKS);
    MH_RemoveHook(MH_ALL_HOOKS);
    FreeConsole();
    FreeLibraryAndExitThread(instance, 0);
}