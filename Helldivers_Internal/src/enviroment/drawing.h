#pragma once
#include <vector>
#include <string>

#include "../lua/luaengine.h"
#include "../../dependencies/imgui/imgui.h"
#include "../../dependencies/imgui/imgui_impl_win32.h"
#include "../../dependencies/imgui/imgui_impl_dx11.h"

namespace draw
{
	class shape
	{
	public:
		ImDrawList* drawList = { 0 };

		ImVec2 cursor	= ImVec2(0.0f, 0.0f);
		ImVec2 position = ImVec2(0.0f, 0.0f);

		float thickness = 0.0f;

		ImU32 color;

		virtual void DrawShape() = 0;
	};

	struct line : shape
	{
		ImVec2 positionEnd		= ImVec2(0.0f, 0.0f);

		void DrawShape() override
		{
			drawList = ImGui::GetWindowDrawList();
			cursor = ImGui::GetCursorScreenPos();

			ImVec2 start = {
				cursor.x + position.x,
				cursor.y + position.y
			};
			ImVec2 end = {
				cursor.x + positionEnd.x,
				cursor.y + positionEnd.y
			};

			drawList->AddLine(start, end, IM_COL32(255, 0, 0, 255), 3.0f);
		}
	};

	struct circle : shape
	{
		float radius = 0.0f; 
		ImVec2 center = ImVec2(0.0f, 0.0f);
		int segments = 32;

		void DrawShape() override 
		{
			drawList = ImGui::GetWindowDrawList();
			cursor = ImGui::GetCursorScreenPos();

			center.x = cursor.x + position.x;
			center.y = cursor.y + position.y;

			color = IM_COL32(255, 0, 0, 255);

			drawList->AddCircleFilled(center, radius, color, segments);
		}


	};

	struct text : shape
	{
		std::string text;

		void DrawShape() override
		{
			drawList = ImGui::GetWindowDrawList();
			cursor = ImGui::GetCursorScreenPos();

			color = IM_COL32(255, 255, 255, 255); // white

			drawList->AddText(position, color, text.c_str());
		}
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
	inline std::vector<std::unique_ptr<shape>> shapes;
	inline std::vector<std::unique_ptr<GUI>> elements;

	int ImGui_Text(lua_State* L);
	int ImGui_DrawLine(lua_State* L);
	int ImGui_DrawCircle(lua_State* L);
	int ClearShapes(lua_State* L);

	int ImGui_Button(lua_State* L);
	int ImGui_Slider(lua_State* L);
	
	void Shapes();
	void GuiElements();
}