#include "esp.h"

UnitInfo esp::GetUnitType(lua_State* L, void* unit)
{
	const char* nameHash = cAPI::unit.name_hash(L, unit);
	size_t len = strlen(nameHash);

	uint32_t id = CRC::Calculate(nameHash, len, CRC::CRC_32());
	auto it = UnitTypeMap.find(id);
	if (it != UnitTypeMap.end())
	{
		return it->second;
	}

	return defaultUnit;
}

void esp::AddUnitDrawJob(lua_State* L, void* unit)
{
	if (!unit || !cAPI::unit.alive(L, unit))
		return;

	auto unitInfo = GetUnitType(L, unit);
	ImVec2 nameTagPos = ImVec2();

	for (const auto& bonePair : unitInfo.bonePairs)
	{
		if (!cAPI::unit.has_node(L, unit, bonePair.a) ||
			!cAPI::unit.has_node(L, unit, bonePair.b))
		{
			continue; 
		}

		auto posA = cAPI::GetNodePos(L, unit, bonePair.a);
		auto posB = cAPI::GetNodePos(L, unit, bonePair.b);

		auto PixelA = WorldToScreen(L, posA);
		auto PixelB = WorldToScreen(L, posB);

		if (bonePair.a == "root")
		{
			nameTagPos = PixelA;
		}

		if (PixelA.x <= 10.0f && PixelA.y <= 10.0f) continue;
		if (PixelB.x <= 10.0f && PixelB.y <= 10.0f) continue;

		auto bone = std::make_unique<draw::line>();
		bone->position = PixelA;
		bone->positionEnd = PixelB;

		draw::shapes.push_back(std::move(bone));
	}

	if (nameTagPos.x > 0.0f && nameTagPos.y > 0.0f)
	{
		if (unitInfo.name == "unknown")
		{
			auto nameHash = cAPI::unit.name_hash(L, unit);
			size_t len = strlen(nameHash);
			uint32_t id = CRC::Calculate(nameHash, len, CRC::CRC_32());
			unitInfo.name = std::to_string(id).c_str();
		}
		
		auto nameTag = std::make_unique<draw::text>();
		nameTag->position = nameTagPos;
		nameTag->text = unitInfo.name;
		draw::shapes.push_back(std::move(nameTag));
	}
}


void esp::GetValidUnits(lua_State* L)
{
	std::vector<void*> units = cAPI::world.units(L);
	esp::validUnitList.clear();

	for (void* unit : units)
	{

		if (!unit || !cAPI::unit.alive(L, unit))
			continue;

		if (!cAPI::unit.has_animation_state_machine(L, unit))
			continue;

		auto animState = cAPI::unit.animation_get_state(L, unit);
		/*if (animState < 1 || animState == 26)
			continue;*/

		validUnitList.push_back(unit);
	}
}

ImVec2 esp::WorldToScreen(lua_State* L, Vector3 point)
{
	Vector3 res = cAPI::back_buffer_size(L);
	Vector3 cameraPos = cAPI::camera.world_position(L);
	auto cameraRot = cAPI::camera.world_rotation(L);
	Vector3 forward = cAPI::quaternion.forward(L, cameraRot);
	
	Vector3 toTarget = point - cameraPos; 
	if(forward.dot(toTarget) < 0)
		return ImVec2();
	
	auto pixel = cAPI::camera.world_to_screen(L, point);
	if (pixel.x > res.x)
		return ImVec2();
	return ImVec2(pixel.x, res.y - pixel.y);
}
