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

void draw::Lines()
{
	int size = lines.size();

	for (int i = 0; i < size; i++)
	{
		ImDrawList* drawList = ImGui::GetWindowDrawList();
		ImVec2 cursorPos = ImGui::GetCursorScreenPos();

		ImVec2 start = { 
			cursorPos.x + lines[i].start.x,
			cursorPos.y + lines[i].start.y 
		};
		ImVec2 end = {
			cursorPos.x + lines[i].end.x,
			cursorPos.y + lines[i].end.y
		};
		std::cout << "Adding line " << start.x << " " << end.x << std::endl;

		drawList->AddLine(start, end, IM_COL32(255, 0, 0, 255), 3.0f);
	}
}