#include "enviroment.h"

int enviroment::HookFunction(lua_State* L)
{
	lua_CFunction target = stingray::api.tocfunction(L, 1);
	if (!target)
	{
		std::cout << "[!] argument 1 must be a C function" << std::endl;
		return -1;
	}
	std::cout << target << std::endl;

	return 0;
}

int enviroment::GetUnitAddr(lua_State* L)
{
	void* unit = stingray::api.lua_topointer(L, 1);
	std::cout << "unit is stored at: 0x" << unit << std::endl;

	return 0;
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

int enviroment::MoveMouse(lua_State* L)
{
	int x = stingray::api.tonumber(L, 1);
	int y = stingray::api.tonumber(L, 2);

	// Only when RMB is held and position is different
	if ((GetAsyncKeyState(VK_RBUTTON) & 0x8000))
	{
		POINT current;
		GetCursorPos(&current);
		if (current.x != x || current.y != y)
		{
			SetCursorPos(x, y);
		}
	}
	return 0;
}
