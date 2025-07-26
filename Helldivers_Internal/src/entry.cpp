#include "entry.h"
#include "lua/luaengine.h"
#include "lua/hooks.h"
#include "helper/script.h"

#include "../dependencies/minhook/Hook.h"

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
    
    /*stingray::getfield(L, LUA_GLOBALSINDEX, "stingray");
    stingray::getfield(L, -1, "Application");
    stingray::getfield(L, -1, "quit");
    void* quitfunction = stingray::tocfunction(L, -1);

    pop(L, 3);*/

    stingray::Execute(L, script.c_str());

CLOSE:
    return;
}

void entry(const HMODULE instance)
{
    console();

    
    std::this_thread::sleep_for(std::chrono::milliseconds(200));

UNLOAD:
    std::cout << "[i] UNLOADED" << std::endl;
    MH_DisableHook(MH_ALL_HOOKS);
    MH_RemoveHook(MH_ALL_HOOKS);
    FreeConsole();
    FreeLibraryAndExitThread(instance, 0);
}