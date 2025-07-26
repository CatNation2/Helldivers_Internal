local app = stingray.Application
local TransformComponent = stingray.TransformComponent
local Matrix4x4 = stingray.Matrix4x4
local EntityManager = stingray.EntityManager
local Unit = stingray.Unit
local IdString64 = stingray.IdString64
local Level = stingray.Level 
local world = app.main_world()
local Script = stingray.Script

local data_component = EntityManager.data_component(world)

local function hide_all_units()
    local units = world:units()
    local num_valid_units = 0

    for i = 1, #units do
        local unit = units[i]

        if unit ~= nil and Unit.alive(unit) then
            local name_hash = Unit.name_hash(unit)

            if Unit.has_node(unit, "head") then
                --local node_index = Unit.node(unit, "head")
                print(i, name_hash)
                num_valid_units = num_valid_units + 1
            end
            --Unit.set_unit_visibility(unit, true)
        end
    end
    print(num_valid_units)
end

local function getscript()
    local info = debug.getinfo(1, "S")
    print(info.source)
end

local original_main_world = hook_function(app.main_world, function()
    print("main_world called")
    return original_main_world()
end)

return true