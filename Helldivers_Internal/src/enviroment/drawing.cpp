#include "drawing.h"

int draw::ImGui_DrawLine(lua_State* L)
{
	auto input = std::make_unique<line>();

	int nargs = stingray::api.gettop(L);
	if (nargs < 4)	
		std::cout << "[!] ImGui_DrawLine not enough arguments" << std::endl;

	input->position.x			= (float)stingray::api.tonumber(L, 1);
	input->position.y			= (float)stingray::api.tonumber(L, 2);
	input->positionEnd.x		= (float)stingray::api.tonumber(L, 3);
	input->positionEnd.y		= (float)stingray::api.tonumber(L, 4);

	shapes.push_back(std::move(input));

	return 0;
}

int draw::ImGui_DrawCircle(lua_State* L)
{
	auto input = std::make_unique<circle>();

	input->position.x	= (float)stingray::api.tonumber(L, 1);
	input->position.y	= (float)stingray::api.tonumber(L, 2);
	input->radius		= (float)stingray::api.tonumber(L, 3);

	shapes.push_back(std::move(input));

	return 0;
}

int draw::ImGui_Text(lua_State* L)
{
	auto input = std::make_unique<text>();

	input->position.x = (float)stingray::api.tonumber(L, 1);
	input->position.y = (float)stingray::api.tonumber(L, 2);
	
	if (stingray::api.gettype(L, 3) == LUA_TNUMBER)
	{
		double num = stingray::api.tonumber(L, 3);
		input->text = std::to_string((int)num);

	}
	else
	{
		const char* str = stingray::api.tostring(L, 3, nullptr);
		input->text = std::string(str ? str : "");
	}

	shapes.push_back(std::move(input));
	return 0;
}

int draw::ClearShapes(lua_State* L)
{
	shapes.clear();
	return 0; 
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

void draw::Shapes()
{
	for (auto& shapeElement : shapes)
	{
		shapeElement->DrawShape();
	}
}

void draw::GuiElements()
{
	for (auto& element : elements)
	{
		element->DrawElement();
	}
}