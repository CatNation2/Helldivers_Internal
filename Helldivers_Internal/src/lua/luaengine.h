#pragma once
#include <windows.h>
#include <stdexcept>
#include <iostream>
#include <chrono>
#include <thread>

#include "../../dependencies/luaJIT/lua.h"
#include "../../dependencies/luaJIT/lauxlib.h"
#include "../../dependencies/luaJIT/luaconf.h"

#define pop(L,n) stingray::api.settop(L, -(n)-1)

namespace stingray
{
	void init();
	void* GetFunction(const char* procName);
	void Execute(lua_State* L, const char* script);
	void Register(lua_State* L, lua_CFunction cFunction, const char* name);
	void PushClosures(lua_State* L);
	void Destroy();

	inline lua_State* cLThread;
	
	struct LuaAPI
	{
		lua_State* (__cdecl* new_state)(void) = nullptr;
		int(__cdecl* load_string)(lua_State*, const char*) = nullptr;
		int(__cdecl* loadbuffer)(lua_State*, const char*, size_t, const char*) = nullptr;
		void(__cdecl* close)(lua_State*) = nullptr;
		int(__cdecl* pcall)(lua_State*, int, int, int) = nullptr;
		double(__cdecl* tonumber)(lua_State*, int) = nullptr;
		void(__cdecl* getfield)(lua_State*, int, const char*) = nullptr;
		void(__cdecl* setfield)(lua_State*, int, const char*) = nullptr;
		void(__cdecl* pushnil)(lua_State*) = nullptr;
		int(__cdecl* next)(lua_State*, int) = nullptr;
		int(__cdecl* gettype)(lua_State*, int) = nullptr;
		const char* (__cdecl* type_name)(lua_State*, int) = nullptr;
		const char* (__cdecl* tostring)(lua_State*, int, size_t*) = nullptr;
		void(__cdecl* settop)(lua_State*, int) = nullptr;
		int(__cdecl* gettop)(lua_State*) = nullptr;
		void(__cdecl* pushcclosure)(lua_State*, lua_CFunction, int) = nullptr;
		void(__cdecl* openlibs)(lua_State*) = nullptr;
		int(__cdecl* getinfo)(lua_State*, const char*, lua_Debug*) = nullptr;
		void(__cdecl* pushvalue)(lua_State*, int) = nullptr;
		lua_State* (__cdecl* newthread)(lua_State*) = nullptr;
		int(__cdecl* luaL_ref)(lua_State*, int) = nullptr;
		lua_CFunction(__cdecl* tocfunction)(lua_State*, int) = nullptr;
		void(__cdecl* lua_rawgeti)(lua_State*, int, int) = nullptr;
		void(__cdecl* lua_replace)(lua_State*, int) = nullptr;
		void(__cdecl* lua_pushinteger)(lua_State*, int) = nullptr;
		void* (__cdecl* lua_topointer)(lua_State*, int) = nullptr;
		void* (__cdecl* lua_touserdata)(lua_State*, int) = nullptr;
		const char* (__cdecl* lua_pushstring)(lua_State*, const char*) = nullptr;
		size_t(__cdecl* lua_objlen)(lua_State*, int) = nullptr;
		int(__cdecl* lua_next)(lua_State*, int) = nullptr;
		void(__cdecl* pushlightuserdata)(lua_State*, void*) = nullptr;
		int(__cdecl* lua_toboolean)(lua_State*, int) = nullptr;
		void* (__cdecl* lua_newuserdata)(lua_State* L, size_t size) = nullptr;
		int(__cdecl* lua_setmetatable)(lua_State* L, int index) = nullptr;
		void(__cdecl* lua_pushnumber)(lua_State* L, lua_Number n) = nullptr;
		void(__cdecl* lua_remove)(lua_State* L, int index) = nullptr;

	};

	inline LuaAPI api;
	inline bool Initialized = false;
}