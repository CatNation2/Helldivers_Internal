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

	inline lua_State* currentThread;
	
	struct LuaAPI
	{
        using luaL_newstate_t     = lua_State*(__cdecl*)();
        using luaL_loadstring_t   = int(__cdecl*)(lua_State*, const char*);
        using luaL_loadbuffer_t   = int(__cdecl*)(lua_State*, const char*, size_t, const char*);
        using lua_close_t         = void(__cdecl*)(lua_State*);
        using lua_pcall_t         = int(__cdecl*)(lua_State*, int, int, int);
        using lua_tonumber_t      = double(__cdecl*)(lua_State*, int);
        using lua_getfield_t      = void(__cdecl*)(lua_State*, int, const char*);
        using lua_setfield_t      = void(__cdecl*)(lua_State*, int, const char*);
        using lua_pushnil_t       = void(__cdecl*)(lua_State*);
        using lua_next_t          = int(__cdecl*)(lua_State*, int);
        using lua_type_t          = int(__cdecl*)(lua_State*, int);
        using lua_typename_t      = const char*(__cdecl*)(lua_State*, int);
        using lua_tostring_t      = const char*(__cdecl*)(lua_State*, int, size_t*);
        using lua_settop_t        = void(__cdecl*)(lua_State*, int);
        using lua_gettop_t        = int(__cdecl*)(lua_State*);
        using lua_pushcclosure_t  = void(__cdecl*)(lua_State*, lua_CFunction, int);
        using luaL_openlibs_t     = void(__cdecl*)(lua_State*);
        using lua_getinfo_t       = int(__cdecl*)(lua_State*, const char*, lua_Debug*);
        using lua_pushvalue_t     = void(__cdecl*)(lua_State*, int);
        using lua_newthread_t     = lua_State*(__cdecl*)(lua_State*);
        using luaL_ref_t          = int(__cdecl*)(lua_State*, int);
        using lua_tocfunction_t   = lua_CFunction(__cdecl*)(lua_State*, int);
		using lua_rawgeti_t		  = void(__cdecl*)(lua_State* L, int index, int n);
		using lua_replace_t		  = void(__cdecl*)(lua_State* L, int index);
		using lua_pushinteger_t	  = void(__cdecl*)(lua_State* L, int index);
		using lua_topointer_t	  = void*(__cdecl*)(lua_State*, int);
		using lua_touserdata_t	  = void*(__cdecl*)(lua_State*, int);

		luaL_newstate_t     new_state = nullptr;
		luaL_loadstring_t   load_string = nullptr;
		luaL_loadbuffer_t   loadbuffer = nullptr;
		lua_close_t         close = nullptr;
		lua_pcall_t         pcall = nullptr;
		lua_tonumber_t      tonumber = nullptr;
		lua_getfield_t      getfield = nullptr;
		lua_setfield_t      setfield = nullptr;
		lua_pushnil_t       pushnil = nullptr;
		lua_next_t          next = nullptr;
		lua_type_t          gettype = nullptr;
		lua_typename_t      type_name = nullptr;
		lua_tostring_t      tostring = nullptr;
		lua_settop_t        settop = nullptr;
		lua_gettop_t        gettop = nullptr;
		lua_pushcclosure_t  pushcclosure = nullptr;
		luaL_openlibs_t     openlibs = nullptr;
		lua_getinfo_t       getinfo = nullptr;
		lua_pushvalue_t     pushvalue = nullptr;
		lua_newthread_t     newthread = nullptr;
		luaL_ref_t          luaL_ref = nullptr;
		lua_tocfunction_t   tocfunction = nullptr;
		lua_rawgeti_t		lua_rawgeti = nullptr;
		lua_replace_t		lua_replace = nullptr;
		lua_pushinteger_t	lua_pushinteger = nullptr;
		lua_topointer_t		lua_topointer = nullptr;
		lua_touserdata_t	lua_touserdata = nullptr;
	};

	inline LuaAPI api;
	inline bool Initialized = false;
}