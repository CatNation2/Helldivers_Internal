#include "drawing.h"

int draw::ImGui_DrawLine(lua_State* L)
{
	line* input = new line();

	int nargs = stingray::api.gettop(L);
	if (nargs < 4)	
		std::cout << "[!] ImGui_DrawLine not enough arguments" << std::endl;

	input->start.x	= (float)stingray::api.tonumber(L, 1);
	input->start.y	= (float)stingray::api.tonumber(L, 2);
	input->end.x	= (float)stingray::api.tonumber(L, 3);
	input->end.y	= (float)stingray::api.tonumber(L, 4);

	lines.push_back(*input);
	delete input;
	return 1;
}

int draw::ImGui_Button(lua_State* L)
{
	auto input = std::make_unique<button>();

	input->label = stingray::api.tostring(L, 1, nullptr);

	if (stingray::api.gettype(L, 2) != LUA_TFUNCTION)
	{
		std::cout << "[!] argument 2 must be a lua function" << std::endl;
		return -1;
	}

	stingray::api.pushvalue(L, 2);
	input->callbackRef = stingray::api.luaL_ref(L, LUA_REGISTRYINDEX);

	input->L = L;

	elements.push_back(std::move(input));
	return 1;
}

int draw::ImGui_Slider(lua_State* L)
{
	auto input = std::make_unique<slider>();

	input->label	= stingray::api.tostring(L, 1, nullptr);
	input->width	= (float)stingray::api.tonumber(L, 2);
	input->min		= (int)stingray::api.tonumber(L, 3);
	input->max		= (int)stingray::api.tonumber(L, 4);

	stingray::api.pushvalue(L, 5);
	input->callbackRef = stingray::api.luaL_ref(L, LUA_REGISTRYINDEX);

	input->L = L;

	elements.push_back(std::move(input));

	return 0;
}

void draw::Lines()
{
	ImDrawList* drawList = ImGui::GetWindowDrawList();
	ImVec2 cursorPos = ImGui::GetCursorScreenPos();

	for (const line& data : lines)
	{
		ImVec2 start = { 
			cursorPos.x + data.start.x,
			cursorPos.y + data.start.y 
		};
		ImVec2 end = {
			cursorPos.x + data.end.x,
			cursorPos.y + data.end.y
		};

		drawList->AddLine(start, end, IM_COL32(255, 0, 0, 255), 3.0f);
	}
}

void draw::GuiElements()
{
	for (auto& element : elements)
	{
		element->DrawElement();
	}
}