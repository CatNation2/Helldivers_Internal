#pragma once
#include <fstream>
#include <string>

#include "../../dependencies/luaJIT/lua.h"
#include "luaengine.h"
#include "../../dependencies/minhook/Hook.h"

namespace hooks
{
	inline lua::lua_pcall_t pcalloriginal = nullptr;
	inline lua::luaL_loadbuffer_t loadbufferoriginal = nullptr;
	inline lua_State* currentState = nullptr;

	lua_State* get_game_state();
	int __cdecl loadbuffer(lua_State* L, const char* buff, size_t sz, const char* name);

	int __cdecl pcall(lua_State* L, int nargs, int nresults, int errfunc);
	int __cdecl dump_stack(lua_State* L, int nargs, int nresults, int errfunc);

	void EnableHooks();
}