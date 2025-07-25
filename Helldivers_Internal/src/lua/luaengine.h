#pragma once
#include <windows.h>
#include <stdexcept>
#include <iostream>
#include <chrono>
#include <thread>

#include "../../dependencies/luaJIT/lua.h"
#include "../../dependencies/luaJIT/lauxlib.h"
#include "../../dependencies/luaJIT/luaconf.h"

#define pop(L,n) lua::settop(L, -(n)-1)

namespace lua
{
	inline bool Intialized = false;

	using luaL_newstate_t = lua_State*(__cdecl*)();
	using luaL_loadstring_t = int(__cdecl*)(lua_State* L, const char* string);
	using luaL_loadbuffer_t = int(__cdecl*)(lua_State* L, const char* buff, size_t sz, const char* name);
	using lua_close_t = void(__cdecl*)(lua_State* L);
	using lua_pcall_t = int(__cdecl*)(lua_State* L, int nargs, int nresults, int errfunc);
	using lua_tonumber_t = double(__cdecl*)(lua_State* L, int num);
	using lua_getfield_t = int(__cdecl*)(lua_State* L, int index, const char* name);
	using lua_setfield_t = void(__cdecl*)(lua_State* L, int index, const char* name);
	using lua_pushnil_t = void(__cdecl*)(lua_State* L);
	using lua_next_t = int(__cdecl*)(lua_State* L, int index);
	using lua_type_t = int(__cdecl*)(lua_State* L, int index);
	using lua_typename_t = const char* (__cdecl*)(lua_State* L, int tp);
	using lua_tostring_t = const char*(__cdecl*)(lua_State* L, int index, size_t* len);
	using lua_settop_t = void(__cdecl*)(lua_State* L, int index);
	using lua_gettop_t = int(__cdecl*)(lua_State* L);
	using lua_pushcclosure_t = void(__cdecl*)(lua_State* L, lua_CFunction fn, int n);
	using luaL_openlibs_t = void(__cdecl*)(lua_State* L);
	using lua_getinfo_t = int(__cdecl*)(lua_State* L, const char* what, lua_Debug* ar);
	using lua_pushvalue_t = void(__cdecl*)(lua_State* L, int idx);
	using lua_newthread_t = lua_State*(__cdecl*)(lua_State* L);
	using luaL_ref_t = int(__cdecl*)(lua_State* L, int index);
	using lua_tocfunction_t = lua_CFunction(__cdecl*)(lua_State* L, int index);

	inline luaL_newstate_t new_state = nullptr;
	inline luaL_loadstring_t load_string = nullptr;
	inline luaL_loadbuffer_t loadbuffer = nullptr;
	inline lua_close_t close = nullptr; 
	inline lua_pcall_t pcall = nullptr; 
	inline lua_tonumber_t tonumber = nullptr;
	inline lua_getfield_t getfield = nullptr; 
	inline lua_setfield_t setfield = nullptr;
	inline lua_pushnil_t pushnil = nullptr; 
	inline lua_type_t gettype = nullptr;
	inline lua_typename_t type_name = nullptr;
	inline lua_tostring_t tostring = nullptr;
	inline lua_settop_t settop = nullptr;
	inline lua_gettop_t gettop = nullptr;
	inline lua_next_t next = nullptr;
	inline lua_pushcclosure_t pushcclosure = nullptr;
	inline luaL_openlibs_t openlibs = nullptr;
	inline lua_getinfo_t getinfo = nullptr;
	inline lua_pushvalue_t pushvalue = nullptr;
	inline lua_newthread_t newthread = nullptr;
	inline luaL_ref_t luaL_ref = nullptr;
	inline lua_tocfunction_t tocfunction = nullptr; 

	void init();
	void* GetFunction(const char* procName);
	int HookFunction(lua_State* L);
	void Execute(lua_State* L, const char* script);

	int Print(lua_State* L);
	int Wait(lua_State* L);

	void PushClosures(lua_State* L);
}