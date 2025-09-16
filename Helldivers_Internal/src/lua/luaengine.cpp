#include "luaengine.h"

#include "../enviroment/enviroment.h"

void stingray::init()
{
	try
	{
		auto bind = [](auto& fn, const char* name) { //binds function to a string? 
			fn = reinterpret_cast<std::remove_reference_t<decltype(fn)>>(GetFunction(name));
			if (!fn) throw std::runtime_error(name);
		};

		bind(api.new_state, "luaL_newstate");
		bind(api.close, "lua_close");
		bind(api.load_string, "luaL_loadstring");
		bind(api.loadbuffer, "luaL_loadbuffer");
		bind(api.pcall, "lua_pcall");
		bind(api.tonumber, "lua_tonumber");
		bind(api.getfield, "lua_getfield");
		bind(api.setfield, "lua_setfield");
		bind(api.pushnil, "lua_pushnil");
		bind(api.gettype, "lua_type");
		bind(api.type_name, "lua_typename");
		bind(api.tostring, "lua_tolstring");
		bind(api.settop, "lua_settop");
		bind(api.gettop, "lua_gettop");
		bind(api.next, "lua_next");
		bind(api.pushcclosure, "lua_pushcclosure");
		bind(api.openlibs, "luaL_openlibs");
		bind(api.getinfo, "lua_getinfo");
		bind(api.pushvalue, "lua_pushvalue");
		bind(api.newthread, "lua_newthread");
		bind(api.luaL_ref, "luaL_ref");
		bind(api.tocfunction, "lua_tocfunction");
		bind(api.lua_rawgeti, "lua_rawgeti");
		bind(api.lua_replace, "lua_replace");
		bind(api.lua_pushinteger, "lua_pushinteger");
		bind(api.lua_topointer, "lua_topointer");
		bind(api.lua_touserdata, "lua_touserdata");
	}
	catch (const std::exception& error)
	{
		std::cout << "[!] stingray::init(): " << error.what() << std::endl;
		return;
	}

	Initialized = true;
}

void stingray::Execute(lua_State* L, const char* script)
{
	if (!Initialized)
		return;

	lua_State* lThread = api.newthread(L);
	int threadRef = api.luaL_ref(L, LUA_REGISTRYINDEX);

	stingray::PushClosures(lThread);

	if (api.load_string(lThread, script) != 0)
	{
		std::cout << "load_string failed" << std::endl;
		pop(lThread, 1);
		return;
	}

	if (api.pcall(lThread, 0, 0, 0) != 0)
	{
		size_t len = 0;
		const char* err = api.tostring(lThread, -1, &len);
		if (err)
			std::cout << "Lua Error: " << std::string(err, len) << std::endl;
		else
			std::cout << "pcall failed (unknown error)" << std::endl;

		pop(lThread, 1);
	}
}

void stingray::Register(lua_State* L, lua_CFunction cFunction, const char* name)
{
	api.pushcclosure(L, cFunction, 0);
	api.setfield(L, LUA_GLOBALSINDEX, name);
}

void stingray::PushClosures(lua_State* L)
{
	Register(L, enviroment::Print, "print");
	Register(L, enviroment::Wait, "wait");
	Register(L, enviroment::HookFunction, "hook_function");
	Register(L, draw::ImGui_DrawLine, "ImGui_DrawLine");
	Register(L, draw::ImGui_Button, "ImGui_Button");
	Register(L, draw::ImGui_Slider, "ImGui_Slider");
	Register(L, draw::ImGui_DrawCircle, "ImGui_DrawCircle");
	Register(L, draw::ClearShapes, "clear_shapes");
	Register(L, draw::ImGui_Text, "ImGui_Text");
	Register(L, enviroment::MoveMouse, "MoveMouse");
	Register(L, enviroment::GetUnitAddr, "GetUnitAddr");
}

void* stingray::GetFunction(const char* procName) 
{
	HMODULE lua51 = GetModuleHandle("lua51.dll");
	if (!lua51)
		return NULL; 

	auto func = GetProcAddress(lua51, procName);
	if (!func)
		throw std::runtime_error(procName);

	return func;
}
