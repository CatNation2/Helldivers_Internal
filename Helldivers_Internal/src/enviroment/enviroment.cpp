#include "enviroment.h"

int enviroment::HookFunction(lua_State* L)
{
	lua_CFunction target = stingray::api.tocfunction(L, 1);
	if (!target)
	{
		std::cout << "[!] argument 1 must be a C function" << std::endl;
		return -1;
	}

	if (stingray::api.gettype(L, 2) != LUA_TFUNCTION)
	{
		std::cout << "[!] argument 2 must be a lua function" << std::endl;
		return -1;
	}

	stingray::api.pushvalue(L, 2);
	int hookref = stingray::api.luaL_ref(L, LUA_REGISTRYINDEX);

	std::cout << "Target CFunction: " << target << std::endl;
	std::cout << "Lua hook ref id: " << hookref << std::endl;
	
	int top = stingray::api.gettop(L);
	auto original = detour::HookCFunction(L, target, hookref);
	stingray::api.settop(L, top);
	std::cout << original << std::endl;
	stingray::api.pushcclosure(L, original, 0);

	return 1;
}

int enviroment::Wait(lua_State* L)
{
	double duration_ms = stingray::api.tonumber(L, 1);
	auto start = std::chrono::high_resolution_clock::now();
	auto wait_duration = std::chrono::duration<double, std::milli>(duration_ms);
	auto end = start + wait_duration;

	while (std::chrono::high_resolution_clock::now() < end)
	{
		std::this_thread::yield();
	}

	return 0;
}

int enviroment::Print(lua_State* L)
{
	int nargs = stingray::api.gettop(L);
	for (int i = 1; i <= nargs; i++)
	{
		size_t len = 0;
		const char* str = stingray::api.tostring(L, i, &len);
		if (str)
			std::cout.write(str, len);
		else
			std::cout << stingray::api.type_name(L, stingray::api.gettype(L, i));

		if (i < nargs)
			std::cout << "\t";
	}
	std::cout << std::endl;
	return 0;
}