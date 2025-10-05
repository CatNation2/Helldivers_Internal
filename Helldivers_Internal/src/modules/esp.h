#pragma once
#include <string>
#include <vector>

#include "../lua/cAPI.h"
#include "../lua/luaengine.h"
#include "../enviroment/drawing.h"
#include "../../dependencies/imgui/imgui.h"
#include "../../dependencies/imgui/imgui_impl_win32.h"
#include "../../dependencies/imgui/imgui_impl_dx11.h"
#include "../../dependencies/CRC/CRC.h"
#include "../helper/units.h"

namespace esp
{
	inline std::vector<void*> validUnitList;
	inline int skipFrame = 0;

	UnitInfo GetUnitType(lua_State* L, void* unit);
	void AddUnitDrawJob(lua_State* L, void* unit);
	void GetValidUnits(lua_State* L);

	ImVec2 WorldToScreen(lua_State* L, Vector3 point);
}