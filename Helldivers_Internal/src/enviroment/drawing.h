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

	class GUI
	{
	public:
		lua_State* L;
		std::string label;
		int callbackRef = LUA_NOREF;

		virtual void ExecuteCallback()
		{
			stingray::api.lua_rawgeti(L, LUA_REGISTRYINDEX, callbackRef);
			stingray::api.pcall(L, 0, 0, 0);
		}

		virtual void DrawElement() = 0;
	};

	struct button : public GUI
	{
		void DrawElement() override
		{
			if (ImGui::Button(label.c_str()))
			{
				ExecuteCallback();
			}
		}
	};

	struct slider : public GUI
	{
		float width = 0;
		int outValue = 0; 
		int min = 0; 
		int max = 0;

		void ExecuteCallback() override
		{
			stingray::api.lua_rawgeti(L, LUA_REGISTRYINDEX, callbackRef);
			stingray::api.lua_pushinteger(L, outValue);
			stingray::api.pcall(L, 1, 0, 0);
		}

		void DrawElement() override
		{
			ImGui::SetNextItemWidth(width);

			if (ImGui::SliderInt(label.c_str(), &outValue, min, max))
			{
				ExecuteCallback();
			}
		}
	};

	inline std::vector<line> lines;
	inline std::vector<std::unique_ptr<GUI>> elements;

	int ImGui_DrawLine(lua_State* L);
	int ImGui_Button(lua_State* L);
	int ImGui_Slider(lua_State* L);
	
	void Lines();
	void GuiElements();
}