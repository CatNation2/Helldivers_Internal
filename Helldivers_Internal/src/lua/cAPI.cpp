#include "cAPI.h"

using namespace cAPI;

lua_CFunction cAPI::GetCFunc(lua_State* L, const char* table, const char* method)
{
	int top = stingray::api.gettop(L);
	stingray::api.getfield(L, LUA_GLOBALSINDEX, "stingray");

	stingray::api.getfield(L, -1, table);
	stingray::api.getfield(L, -1, method);

	lua_CFunction func = stingray::api.tocfunction(L, -1);
	stingray::api.settop(L, top);

	return func;
}

BOOL cAPI::IsValidUnit(lua_State* L, void* unit)
{
	if (!cAPI::unit.alive(L, unit))
		return false; 

	if (!cAPI::unit.has_animation_state_machine(L, unit))
		return false;

	auto animState = cAPI::unit.animation_get_state(L, unit); 
	if (animState == 26 || animState == 0)
		return false;

	return true;
}

Vector3 cAPI::GetNodePos(lua_State* L, void* unit, const char* name)
{
	if (!unit)
		return { 0, 0, 0 };

	if (cAPI::unit.has_node(L, unit, name))
	{
		auto nodeIndex = cAPI::unit.node(L, unit, name); 
		if(!nodeIndex) 
			return { 0, 0, 0 };

		auto position = cAPI::unit.world_position(L, unit, nodeIndex);

		return position;
	}

	return { 0, 0, 0 };
}

Vector3 cAPI::back_buffer_size(lua_State* L)
{
	int top = stingray::api.gettop(L);
	auto func = GetCFunc(L, "Application", "back_buffer_size");

	func(L);
	float x = stingray::api.tonumber(L, -2);
	float y = stingray::api.tonumber(L, -1);
	stingray::api.settop(L, top);

	return { x, y, 0 };
}

BOOL Unit::alive(lua_State* L, void* unit)
{
	if (!unit)
		return false;

	int top = stingray::api.gettop(L);
	auto alive = GetCFunc(L, "Unit", "alive");

	stingray::api.pushlightuserdata(L, unit);
	alive(L);

	BOOL result = stingray::api.lua_toboolean(L, -1);
	stingray::api.settop(L, top);

	return result;
}

BOOL Unit::has_node(lua_State* L, void* unit, const char* name)
{
	if (!unit)
		return false;

	int top = stingray::api.gettop(L);
	auto has_node = GetCFunc(L, "Unit", "has_node");

	stingray::api.pushlightuserdata(L, unit);
	stingray::api.lua_pushstring(L, name);
	has_node(L);

	BOOL result = stingray::api.lua_toboolean(L, -1);
	stingray::api.settop(L, top);

	return result; 
}

BOOL Unit::has_animation_state_machine(lua_State* L, void* unit)
{
	if (!unit)
		return false;

	int top = stingray::api.gettop(L);
	auto has_animation_state_machine = GetCFunc(L, "Unit", "has_animation_state_machine");

	stingray::api.pushlightuserdata(L, unit);
	has_animation_state_machine(L);

	BOOL result = stingray::api.lua_toboolean(L, -1);

	stingray::api.settop(L, top);

	return result;
}

int Unit::node(lua_State* L, void* unit, const char* name)
{
	if (!unit)
		return false;

	int top = stingray::api.gettop(L);
	auto node = GetCFunc(L, "Unit", "node");

	stingray::api.pushlightuserdata(L, unit);
	stingray::api.lua_pushstring(L, name);
	node(L);

	int nodeIndex = stingray::api.tonumber(L, -1);

	stingray::api.settop(L, top);

	return nodeIndex;
}

int Unit::animation_get_state(lua_State* L, void* unit)
{
	if (!unit)
		return -1;

	int top = stingray::api.gettop(L);
	auto animation_get_state = GetCFunc(L, "Unit", "animation_get_state");

	stingray::api.pushlightuserdata(L, unit);
	animation_get_state(L);

	int nresults = stingray::api.gettop(L) - top; 
	int state = -1;

	for (int i = -nresults; i < 0; i++) 
	{
		if (stingray::api.gettype(L, i) == LUA_TNUMBER) 
		{
			state = static_cast<int>(stingray::api.tonumber(L, i));
			break; 
		}
	}

	stingray::api.settop(L, top);
	return state;
}

void* Unit::camera(lua_State* L, void* unit, int i)
{
	if (!unit)
		return nullptr;

	int top = stingray::api.gettop(L);
	auto camera = GetCFunc(L, "Unit", "camera");

	stingray::api.pushlightuserdata(L, unit);
	stingray::api.lua_pushinteger(L, i);
	camera(L);

	void* result = stingray::api.lua_touserdata(L, -1);
	stingray::api.settop(L, top);

	return result;
}

Vector3 Unit::world_position(lua_State* L, void* unit, int i)
{
	if (!unit)
		return { 0,0,0 };

	int top = stingray::api.gettop(L);
	auto world_position = GetCFunc(L, "Unit", "world_position");

	stingray::api.pushlightuserdata(L, unit);
	stingray::api.lua_pushinteger(L, i);

	world_position(L);

	float* f = (float*)stingray::api.lua_touserdata(L, -1);

	Vector3 pos{ f[1], f[2], f[3] }; //lua index starts at 1

	stingray::api.settop(L, top);

	return pos;
}

const char* Unit::name_hash(lua_State* L, void* unit)
{
	if (!unit)
		return NULL;

	int top = stingray::api.gettop(L);
	auto name_hash = GetCFunc(L, "Unit", "name_hash");

	stingray::api.pushlightuserdata(L, unit);
	name_hash(L);

	auto hash = stingray::api.tostring(L, -1, nullptr);

	stingray::api.settop(L, top);

	return hash;
}

std::vector<const char*> Unit::bones(lua_State* L, void* unit)
{
	if (!unit)
		return std::vector<const char*>();

	int top = stingray::api.gettop(L);
	auto bones = GetCFunc(L, "Unit", "bones"); 

	stingray::api.pushlightuserdata(L, unit);
	bones(L); 

	auto type = stingray::api.type_name(L, -1);
	std::cout << type << std::endl;

	stingray::api.settop(L, top);

	return std::vector<const char*>();
}

std::vector<void*> World::units(lua_State* L)
{
	std::vector<void*> unit_table;

	int top = stingray::api.gettop(L);

	auto main_world = GetCFunc(L, "Application", "main_world");
	auto units_fn = GetCFunc(L, "World", "units");

	if (!main_world || !units_fn) {
		stingray::api.settop(L, top);
		return unit_table;
	}

	main_world(L);                 // pushes world
	stingray::api.pushvalue(L, -1);// duplicate world for units(world)
	units_fn(L);                   // pushes table of units

	if (stingray::api.gettype(L, -1) != LUA_TTABLE) {
		stingray::api.settop(L, top);
		return unit_table;
	}

	stingray::api.pushnil(L); // first key
	while (stingray::api.lua_next(L, -2)) {
		// stack: ... table key value
		if (stingray::api.gettype(L, -1) == LUA_TLIGHTUSERDATA) {
			void* unit = stingray::api.lua_touserdata(L, -1);

			unit_table.push_back(unit);
		}
		pop(L, 1); // pop value only, keep key for lua_next
	}

	stingray::api.settop(L, top);
	return unit_table;
}

void Camera::get_camera(lua_State* L)
{
	int top = stingray::api.gettop(L);

	const char* script = R"(
		local Unit = stingray.Unit
		local world = stingray.Application.main_world()
		local units = world:units()
		cu = units[1]
		return Unit.camera(cu, 1)
	)";

	stingray::api.load_string(L, script);
	stingray::api.pcall(L, 0, 1, 0);
	auto camera = stingray::api.lua_touserdata(L, -1);

	stingray::api.settop(L, top);

	CU = camera;
	hasCU = true;
}

void stVector3::PushVector3(lua_State* L, Vector3 vec3)
{
	stingray::api.getfield(L, LUA_GLOBALSINDEX, "stingray");
	stingray::api.getfield(L, -1, "Vector3");
	stingray::api.lua_remove(L, -2);

	stingray::api.lua_pushnumber(L, vec3.x);
	stingray::api.lua_pushnumber(L, vec3.y);
	stingray::api.lua_pushnumber(L, vec3.z);

	stingray::api.pcall(L, 3, 1, 0);
}

Vector3 Camera::world_to_screen(lua_State* L, Vector3 point)
{
	if (!hasCU)
		get_camera(L);
	
	auto world_to_screen = GetCFunc(L, "Camera", "world_to_screen");
	int top = stingray::api.gettop(L);

	stingray::api.pushlightuserdata(L, CU);
	stvec3.PushVector3(L, point);
	world_to_screen(L);
	float* f = (float*)stingray::api.lua_touserdata(L, -2);

	Vector3 pos{ f[1], f[2], f[3]};

	stingray::api.settop(L, top);

	return pos;
}

void* Camera::world_rotation(lua_State* L)
{
	if (!hasCU)
		get_camera(L);

	int top = stingray::api.gettop(L);
	auto world_rotation = GetCFunc(L, "Camera", "world_rotation");

	stingray::api.pushlightuserdata(L, CU);
	world_rotation(L);
	void* quat = stingray::api.lua_touserdata(L, -1);
	stingray::api.settop(L, top);

	return quat;
}

Vector3 Camera::world_position(lua_State* L)
{
	if (!hasCU)
		get_camera(L);

	int top = stingray::api.gettop(L);
	auto world_position = GetCFunc(L, "Camera", "world_position");

	stingray::api.pushlightuserdata(L, CU);
	world_position(L);

	float* f = (float*)stingray::api.lua_touserdata(L, -1);

	Vector3 pos{ f[1], f[2], f[3] };
	stingray::api.settop(L, top);

	return pos;
}

Vector3 Quaternion::forward(lua_State* L, void* quat)
{
	int top = stingray::api.gettop(L);
	auto forward = GetCFunc(L, "Quaternion", "forward");

	stingray::api.pushlightuserdata(L, quat);
	forward(L);

	float* f = (float*)stingray::api.lua_touserdata(L, -1);

	Vector3 pos{ f[1], f[2], f[3] };
	stingray::api.settop(L, top);

	return pos; 
}
