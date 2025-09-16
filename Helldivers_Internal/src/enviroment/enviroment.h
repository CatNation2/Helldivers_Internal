#pragma once
#include "../lua/luaengine.h"
#include "../lua/hooks.h"
#include "detour.h"
#include "drawing.h"

namespace enviroment
{
	int Print(lua_State* L);
	int Wait(lua_State* L);
	int HookFunction(lua_State* L);
	int GetUnitAddr(lua_State* L);
	int MoveMouse(lua_State* L);
}