local app = stingray.Application
local world = app.main_world()
local TransformComponent = stingray.TransformComponent
local Matrix4x4 = stingray.Matrix4x4
local EntityManager = stingray.EntityManager
local Unit = stingray.Unit
local component = EntityManager.data_component(world)
local transform = EntityManager.transform_component(world)
local IdString64 = stingray.IdString64

local function hide_all_units()
    local units = world:units()
    for i = 1, #units do
        local unit = units[i]
        local name_hash = Unit.name_hash(unit)
        
        if Unit.alive(unit) then 
            Unit.debug_draw_all_jiggle_bones(unit)
        end
    end
end

hide_all_units()
return true