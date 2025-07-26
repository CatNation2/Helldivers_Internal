#pragma once
#include "../lua/luaengine.h"
#include "../lua/hooks.h"
#include "detour.h"

namespace enviroment
{
	int Print(lua_State* L);
	int Wait(lua_State* L);
	int HookFunction(lua_State* L);
}