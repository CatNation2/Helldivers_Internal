#pragma once
#include <vector>

#include "../lua/luaengine.h"
#include "../../dependencies/imgui/imgui.h"
#include "../../dependencies/imgui/imgui_impl_win32.h"
#include "../../dependencies/imgui/imgui_impl_dx11.h"

namespace draw
{
	struct line
	{
		ImVec2 start	= ImVec2(0.0f, 0.0f);
		ImVec2 end		= ImVec2(0.0f, 0.0f);
		
		ImVec4 color = ImVec4(0.0f, 0.0f, 0.0f, 0.0f); 
		
		float thickness = 0.0f;
	};

	inline std::vector<line> lines;

	int ImGui_DrawLine(lua_State* L);
	void Lines();
}