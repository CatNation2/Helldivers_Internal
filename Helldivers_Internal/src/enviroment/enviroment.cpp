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

int enviroment::NameHashToID(lua_State* L)
{
	size_t len;
	const char* nameHash = stingray::api.tostring(L, 1, &len);
	
	uint32_t id = CRC::Calculate(nameHash, len, CRC::CRC_32());

	stingray::api.lua_pushinteger(L, id); //push return 

	return 1;
}

int enviroment::UnitType(lua_State* L)
{
	size_t len;
	const char* nameHash = stingray::api.tostring(L, 1, &len);

	uint32_t id = CRC::Calculate(nameHash, len, CRC::CRC_32());

	auto it = UnitTypeMap.find(id);
	if (it != UnitTypeMap.end())
	{
		stingray::api.lua_pushstring(L, it->second.name);
	}
	else
	{
		stingray::api.pushnil(L);
	}

	return 1;
}

int enviroment::EspRender(lua_State* L)
{
	draw::shapes.clear();

	for (void* unit : esp::validUnitList)
		esp::AddUnitDrawJob(L, unit);

	return 0;
}

int enviroment::EspGetUnits(lua_State* L)
{
	static int accumulator = 0;
	accumulator += 1;

	if (accumulator > 25)
	{
		esp::GetValidUnits(L);
		accumulator = 0;
	}

	return 0;
}