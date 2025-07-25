#include "luaengine.h"

void lua::init()
{
	try
	{
		new_state = reinterpret_cast<luaL_newstate_t>(GetFunction("luaL_newstate"));
		close = reinterpret_cast<lua_close_t>(GetFunction("lua_close"));
		load_string = reinterpret_cast<luaL_loadstring_t>(GetFunction("luaL_loadstring"));
		loadbuffer = reinterpret_cast<luaL_loadbuffer_t>(GetFunction("luaL_loadbuffer"));
		pcall = reinterpret_cast<lua_pcall_t>(GetFunction("lua_pcall"));
		tonumber = reinterpret_cast<lua_tonumber_t>(GetFunction("lua_tonumber"));
		getfield = reinterpret_cast<lua_getfield_t>(GetFunction("lua_getfield"));
		setfield = reinterpret_cast<lua_setfield_t>(GetFunction("lua_setfield"));
		pushnil = reinterpret_cast<lua_pushnil_t>(GetFunction("lua_pushnil"));
		type_name = reinterpret_cast<lua_typename_t>(GetFunction("lua_typename"));
		gettype = reinterpret_cast<lua_type_t>(GetFunction("lua_type"));
		tostring = reinterpret_cast<lua_tostring_t>(GetFunction("lua_tolstring"));
		settop = reinterpret_cast<lua_settop_t>(GetFunction("lua_settop"));
		gettop = reinterpret_cast<lua_gettop_t>(GetFunction("lua_gettop"));
		next = reinterpret_cast<lua_next_t>(GetFunction("lua_next"));
		pushcclosure = reinterpret_cast<lua_pushcclosure_t>(GetFunction("lua_pushcclosure"));
		openlibs = reinterpret_cast<luaL_openlibs_t>(GetFunction("luaL_openlibs"));
		getinfo = reinterpret_cast<lua_getinfo_t>(GetFunction("lua_getinfo"));
		pushvalue = reinterpret_cast<lua_pushvalue_t>(GetFunction("lua_pushvalue"));
		newthread = reinterpret_cast<lua_newthread_t>(GetFunction("lua_newthread"));
		luaL_ref = reinterpret_cast<luaL_ref_t>(GetFunction("luaL_ref"));
		tocfunction = reinterpret_cast<lua_tocfunction_t>(GetFunction("lua_tocfunction"));
	}
	catch (const std::exception& error)
	{
		std::cout << "[!] lua::init() Failed" << std::endl;
		return;
	}

	Intialized = true;
}


void lua::Execute(lua_State* L, const char* script)
{
	if (!Intialized)
		return;

	lua_State* lThread = newthread(L);
	int threadRef = luaL_ref(L, LUA_REGISTRYINDEX);

	lua::PushClosures(lThread);

	if (load_string(lThread, script) != 0)
	{
		std::cout << "load_string failed" << std::endl;
		pop(lThread, 1);
		return;
	}

	if (pcall(lThread, 0, 0, 0) != 0)
	{
		size_t len = 0;
		const char* err = tostring(lThread, -1, &len);
		if (err)
			std::cout << "Lua Error: " << std::string(err, len) << std::endl;
		else
			std::cout << "pcall failed (unknown error)" << std::endl;
		
		pop(lThread, 1);
	}
}

int lua::Print(lua_State* L)
{
	int nargs = gettop(L);
	for (int i = 1; i <= nargs; i++)
	{
		size_t len = 0;
		const char* str = tostring(L, i, &len);
		if (str)
			std::cout.write(str, len);
		else
			std::cout << type_name(L, gettype(L, i));

		if (i < nargs)
			std::cout << "\t";
	}
	std::cout << std::endl;
	return 0;
}

int lua::Wait(lua_State* L)
{
	double duration_ms = lua::tonumber(L, 1);  
	auto start = std::chrono::high_resolution_clock::now();
	auto wait_duration = std::chrono::duration<double, std::milli>(duration_ms);
	auto end = start + wait_duration;

	while (std::chrono::high_resolution_clock::now() < end) 
	{
		std::this_thread::yield();
	}

	return 0;
}

void lua::PushClosures(lua_State* L)
{
	lua::pushcclosure(L, Print, 0);
	lua::setfield(L, LUA_GLOBALSINDEX, "print");

	lua::pushcclosure(L, Wait, 0);
	lua::setfield(L, LUA_GLOBALSINDEX, "wait");

	lua::pushcclosure(L, HookFunction, 0);
	lua::setfield(L, LUA_GLOBALSINDEX, "hook_function");
}

void* lua::GetFunction(const char* procName) 
{
	HMODULE lua51 = GetModuleHandle("lua51.dll");
	if (!lua51)
		return NULL; 

	auto func = GetProcAddress(lua51, procName);
	if (!func)
		throw std::runtime_error(procName);

	return func;
}

int lua::HookFunction(lua_State* L)
{
	lua_CFunction target = tocfunction(L, 1);
	if (!target)
	{
		std::cout << "[!] argument 1 must be a C function" << std::endl;
		return -1;
	}
		
	if (gettype(L, 2) != LUA_TFUNCTION)
	{
		std::cout << "[!] argument 2 must be a lua function" << std::endl;
	}
		
	pushvalue(L, 2);
	int hook = luaL_ref(L, LUA_REGISTRYINDEX);

	std::cout << target << std::endl;
	std::cout << hook << std::endl;

	return 0;
}