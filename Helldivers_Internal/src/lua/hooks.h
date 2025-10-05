#pragma once
#include <fstream>
#include <string>
#include <vector>

#include "luaengine.h"
#include "../../dependencies/minhook/Hook.h"

namespace hooks
{
	using pcall_t = int(__cdecl*)(lua_State*, int, int, int);

	inline lua_State* currentState = nullptr;

	lua_State* get_game_state();
	void EnableHooks();

	int __cdecl pcall(lua_State* L, int nargs, int nresults, int errfunc);

	inline pcall_t pcalloriginal = nullptr;
	inline lua_CFunction CFunctionoriginal = nullptr;
}