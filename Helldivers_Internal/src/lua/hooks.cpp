#include "hooks.h"

int __cdecl hooks::pcall(lua_State* L, int nargs, int nresults, int errfunc)
{
    int top = lua::gettop(L);

    currentState = L;
    lua::settop(L, top);

    return pcalloriginal(L, nargs, nresults, errfunc);
}

lua_State* hooks::get_game_state()
{
    while (!currentState)
        Sleep(100);

    return currentState;
}

int __cdecl hooks::loadbuffer(lua_State* L, const char* buff, size_t sz, const char* name)
{
    static int dumpindex = 0;
    std::string path = std::string("dump") + std::to_string(dumpindex) + std::string(".luajit");

    std::ofstream outputFile(path, std::ios::binary);

    if (!outputFile.is_open())
        return loadbufferoriginal(L, buff, sz, name);

    outputFile.write(buff, sz);
    outputFile.close();
    
    std::cout << "[lua Load]" << name << ", size: " << sz << std::endl;
    std::cout << "Code:\n" << std::string(buff, sz) << std::endl;

    dumpindex++;
    return loadbufferoriginal(L, buff, sz, name);
}

void hooks::EnableHooks()
{
    if (MH_Initialize())
        std::cout << "[!] MH_init failed" << std::endl;
    lua::init();
    auto status = MH_CreateHook(
        lua::pcall,
        &hooks::pcall,
        reinterpret_cast<void**>(&pcalloriginal)
    );
    /*auto status = MH_CreateHook(
        lua::loadbuffer,
        &hooks::loadbuffer,
        reinterpret_cast<void**>(&loadbufferoriginal)
    );*/
    if (status != MH_OK)
        std::cout << "[!] MH_CreateHook failed: " << std::hex << status << std::endl;

    if (MH_EnableHook(MH_ALL_HOOKS))
        std::cout << "[!] MH_EnableHook failed" << std::endl;
}