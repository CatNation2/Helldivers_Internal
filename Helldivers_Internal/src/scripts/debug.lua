local Application = stingray.Application
local World = stingray.World
local world = Application.main_world()
local Level = stingray.Level
local Unit = stingray.Unit
local EntityManager = stingray.EntityManager
local TransformComponent = stingray.TransformComponent
local Matrix4x4 = stingray.Matrix4x4
local Script = stingray.Script

local function list_plugins()
    local plugins = stingray.PluginManager.loaded_plugins()
    for i, plugin in pairs(plugins) do 
        print(plugin)
    end
end

local function GetHeadPos(unit)
    if Unit.has_node(unit, "head") then 
        local node_index = Unit.node(unit, "head")
        local pos = Unit.world_position(unit, node_index)
        print("found")
        return pos
    end
    return false
end

local function hide_all_units()
    local units = world:units()
    
    for i, unit in pairs(units) do 
        if unit ~= nil and Unit.alive(unit) and Unit.has_camera(unit) then 
            GetHeadPos(unit)
        end
    end
end

penis = 0

--hide_all_units()
ImGui_DrawLine(500, 1000, 600, 2000)

local function draw_test()
    ImGui_Button("dick", function()
        print("clicked")
    end)

    ImGui_Slider("slider", 50, 0, 100, function(value)
        print(value)
    end)
end

draw_test()

return
            