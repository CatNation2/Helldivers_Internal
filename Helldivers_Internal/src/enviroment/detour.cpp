#include "detour.h"

int testhook(lua_State* L)
{
    std::cout << "test hook called" << std::endl;
    return 0;
}

void PrintBytes(PBYTE addr)
{
    if (addr != nullptr)
    {
        for (int i = 0; i < 8; i++)
        {
            std::cout << " " << std::hex << static_cast<int>(addr[i]);
        }
        std::cout << std::dec << std::endl;
    }
}

lua_CFunction detour::HookCFunction(lua_State* L, lua_CFunction target, int hook_ref_index)
{
    HookedFuncInfo* info = new HookedFuncInfo();
    info->ref = hook_ref_index;
    info->name = "testing";
    info->g_original = nullptr;

    void* JMPADDR = CreateDetour(info);
    if (!JMPADDR)
    {
        std::cout << "[!] CreateDetour" << std::endl;
        return nullptr;
    }

    if (MH_CreateHook((void*)target, JMPADDR, (void**)&info->g_original) != MH_OK)
    {
        std::cout << "[!] MH_CreateHook JMPADDR failed" << std::endl;
        return nullptr;
    }

    auto status = MH_EnableHook((void*)target);
    if (status != MH_OK)
        std::cout << "[!] MH_EnableHook JMPADDR: " << status << std::endl;

    return (lua_CFunction)info->g_original;
}

int detour::HookDispatcher(lua_State* L, HookedFuncInfo* info)
{
    int nargs = stingray::api.gettop(L);

    stingray::api.lua_rawgeti(L, LUA_REGISTRYINDEX, info->ref);
    for (int i = 1; i <= nargs; i++)
        stingray::api.pushvalue(L, i);

    if (stingray::api.pcall(L, nargs, LUA_MULTRET, 0) != 0)
    {
        size_t len = 0;
        const char* err = stingray::api.tostring(L, -1, &len);
        if (err)
            std::cout << "Lua Error: " << std::string(err, len) << std::endl;
    }

    int returns = stingray::api.gettop(L) - nargs;

    return stingray::api.gettop(L);
}

void* detour::CreateDetour(HookedFuncInfo* info)
{
    unsigned char shellcode[32] = {
        0x48, 0xBA,                 // mov rdx, imm64
        0,0,0,0,0,0,0,0,            // <-- HookedFuncInfo* 
        0x48, 0xB8,                 // mov rax, imm64
        0,0,0,0,0,0,0,0,            // <-- HookDispatcher 
        0xFF, 0xE0                  // jmp rax
    };
    size_t size = sizeof(shellcode);
    DWORD dwOldProtect;

    void* JMPADDR = VirtualAlloc(
        nullptr,
        size,
        MEM_COMMIT | MEM_RESERVE,
        PAGE_READWRITE
    );
    
    *(uint64_t*)(shellcode + 2) = (uint64_t)info;
    *(uint64_t*)(shellcode + 12) = (uint64_t)&HookDispatcher;
    
    memcpy(JMPADDR, shellcode, size);
    VirtualProtect(JMPADDR, size, PAGE_EXECUTE_READ, &dwOldProtect);

    return JMPADDR;
}