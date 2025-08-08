local Application = stingray.Application
local World = stingray.World
local world = Application.main_world()
local Level = stingray.Level
local Unit = stingray.Unit
local EntityManager = stingray.EntityManager
local TransformComponent = stingray.TransformComponent
local Matrix4x4 = stingray.Matrix4x4

local function hide_all_units()
    local units = world:units()
    
    for i, unit in pairs(units) do 
        if unit ~= nil and Unit.alive(unit) then 
            Unit.set_unit_visibility(unit, true)
        end
    end
end

--hide_all_units()
ImGui_DrawLine(500, 1000, 600, 2000)

return
            