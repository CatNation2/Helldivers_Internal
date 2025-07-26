#pragma once
#include <Windows.h>
#include <vector>
#include <fstream>
#include <string>
#include <vector>

#include "../lua/luaengine.h"
#include "../../dependencies/minhook/Hook.h"


struct HookedFuncInfo
{
	const char* name			= nullptr;
	uint64_t	ref				= 0;
	lua_CFunction g_original	= nullptr;
};

namespace detour
{
	lua_CFunction HookCFunction(lua_State* L, lua_CFunction target, int hook_ref_index);
	int HookDispatcher(lua_State* L, HookedFuncInfo* info);
	void* CreateDetour(HookedFuncInfo* info);
}