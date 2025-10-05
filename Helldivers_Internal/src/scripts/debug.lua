local Application = stingray.Application
local World = stingray.World
local world = Application.main_world()
local Level = stingray.Level
local Unit = stingray.Unit
local EntityManager = stingray.EntityManager
local TransformComponent = stingray.TransformComponent
local Matrix4x4 = stingray.Matrix4x4
local Script = stingray.Script
local Camera = stingray.Camera
local IdString64 = Application.IdString64
local Quaternion = stingray.Quaternion
local Vector3 = stingray.Vector3
local IdString64 = stingray.IdString64

--[[
valid nodes: 
neck 
head
root
skeleton
]]--

local function GetNodePos(unit, nodeName)
    if not unit or not Unit.alive(unit) then
        return nil
    end

    local idx = Unit.has_node(unit, nodeName) and Unit.node(unit, nodeName)
    if not idx then
        return nil
    end

    return Unit.world_position(unit, idx)
end

local function find_local_camera()
    local units = world:units()
    
    return units[1]
end

local camera_unit = find_local_camera()
local camera = Unit.camera(camera_unit, 1)
local res_x, res_y = Application.back_buffer_size()

local function is_in_front_of_camera(camera, pos)
    local cam_pos = Camera.world_position(camera)
    local forward = Quaternion.forward(Camera.world_rotation(camera))
    local to_target = pos - cam_pos
    return Vector3.dot(forward, to_target) > 0
end

local function position_to_screen(pos, radius_scale)
    if not is_in_front_of_camera(camera, pos) then
        return nil
    end

    local screen = Camera.world_to_screen(camera, pos)
    if not screen then
        return nil
    end

    local cam_pos = Camera.world_position(camera) 
    local dist = Vector3.length(pos - cam_pos)

    return {
        x = screen.x,
        y = res_y - screen.y,
        radius = math.max(3, (radius_scale or 100) / (dist + 1))
    }
end

local draw_cache = { };
local unit_cache = { };

local NODE_HEAD = "head"
local NODE_ROOT = "StingrayEntityRoot"
local done = false; 

find_local_camera()

function oldupdate(dt)
    local cache = draw_cache
    for i = 1, #cache do cache[i] = nil end -- clear without realloc
    local i = 0

    for i, unit in ipairs(world:units()) do
        local headPos = GetNodePos(unit, NODE_HEAD)
        local skelePos = GetNodePos(unit, NODE_ROOT)

        local name_hash = Unit.name_hash(unit)
        local id = NameHashToID(name_hash)
        local utype = unit_type(name_hash)

        if headPos and skelePos then 
            local headScreen = position_to_screen(headPos)
            local skeleScreen = position_to_screen(skelePos)

            if headScreen and skeleScreen then
                if Unit.has_animation_state_machine(unit) then
                    local animation_state = Unit.animation_get_state(unit)
                    if animation_state ~= 0 and animation_state ~= 26 then
                        -- fast O(1) check
                        if not unit_cache[id] then 
                            unit_cache[id] = true
                            if utype then
                                local bones = Unit.bones(unit)
                                print(tostring(unit) .. " has bones: ") 
                                --for _, bone in ipairs(bones) do
                                    --print(bone)
                                --end
                                print("++++++++++++++++++++++++++++++++")
                            end
                        end

                        i = i + 1
                        cache[i] = {
                            x  = headScreen.x,
                            y  = headScreen.y,
                            x2 = skeleScreen.x,
                            y2 = skeleScreen.y,
                            name = utype or id,
                            aState = animation_state
                        }
                    end
                end
            end
        end
    end
end


local position_counts = {}

function oldrender(dt)
    if not draw_cache then return end
    clear_shapes()

    for _, item in ipairs(draw_cache) do
        local key = item.x .. "_" .. item.y
        position_counts[key] = (position_counts[key] or 0) + 1
        local offset = (position_counts[key]-1) * 15

        ImGui_DrawLine(item.x, item.y, item.x2, item.y2)
        ImGui_Text(item.x, item.y + 10 + offset, tostring(item.name))
        ImGui_Text(item.x, item.y - 20 - offset, tostring(item.aState))
    end
end

function update(dt)
    render_esp()
end

function render(dt)
    esp_get_units()
end

local function draw_test()

    ImGui_Button("camera rot", function()
        local current_rot = Unit.local_rotation(camera_unit, 1)
        local yaw_delta = Quaternion.axis_angle(Vector3(0, 0, 1), math.rad(1))
        local right = Quaternion.right(current_rot)
        local pitch_delta = Quaternion.axis_angle(right, math.rad(-0.5))

        local new_rot = Quaternion.multiply(yaw_delta, current_rot)
        new_rot = Quaternion.multiply(pitch_delta, new_rot)
        Camera.set_local_rotation(camera, camera_unit, new_rot)
    end)

    ImGui_Slider("slider", 50, 0, 100, function(value)
        print(value)
    end)
end

draw_test()

return
            