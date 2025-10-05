#pragma once
#include <stdio.h>

#include "../lua/luaengine.h"
#include "../lua/hooks.h"
#include "detour.h"
#include "drawing.h"
#include "../../dependencies/CRC/CRC.h"
#include "../helper/units.h"
#include "../modules/esp.h"

namespace enviroment
{
	int Print(lua_State* L);
	int Wait(lua_State* L);
	int HookFunction(lua_State* L);
	int GetUnitAddr(lua_State* L);
	int MoveMouse(lua_State* L);
	int NameHashToID(lua_State* L);
	int UnitType(lua_State* L);
	int EspRender(lua_State* L);
	int EspGetUnits(lua_State* L);
}