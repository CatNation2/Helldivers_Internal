#pragma once
#include <vector>

#include "luaengine.h"
#include "../helper/math_types.h"

namespace cAPI
{
    lua_CFunction GetCFunc(lua_State* L, const char* table, const char* method); 
    BOOL IsValidUnit(lua_State* L, void* unit);
    Vector3 GetNodePos(lua_State* L, void* unit, const char* name);
    Vector3 back_buffer_size(lua_State* L);

    class Unit
    {
    public:
        BOOL alive(lua_State* L, void* unit);
        BOOL has_node(lua_State* L, void* unit, const char* name);
        BOOL has_animation_state_machine(lua_State* L, void* unit);

        int node(lua_State* L, void* unit, const char* name);
        int animation_get_state(lua_State* L, void* unit);
        
        void* camera(lua_State* L, void* unit, int i);

        Vector3 world_position(lua_State* L, void* unit, int i);

        const char* name_hash(lua_State* L, void* unit);

        std::vector<const char*> bones(lua_State* L, void* unit);

    }inline unit;

    class Camera
    {
    public:
        bool hasCU = false; 
        void* CU = nullptr;

        void get_camera(lua_State* L);
        void* world_rotation(lua_State* L);

        Vector3 world_to_screen(lua_State* L, Vector3 point);
        Vector3 world_position(lua_State* L);
    }inline camera;
    
    class World
    {
    public:
        std::vector<void*> units(lua_State*L);
    }inline world;

    class stVector3
    {
    public:
        void PushVector3(lua_State* L, Vector3 vec3);
    }inline stvec3;

    class Quaternion
    {
    public:
        Vector3 forward(lua_State* L, void* quat);
    }inline quaternion;
}
