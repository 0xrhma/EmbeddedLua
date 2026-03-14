local ball = require('ball')
local math = require('math')

local boxWidth = 600
local boxHeight = 400



local objects = {}

function Gval()
    return math.random(50, 120)
end

for i = 1, 100 do
    table.insert(objects, ball:new(Gval(), Gval(), Gval(), Gval(), boxWidth, boxHeight, math.random(0, 3)))
end

function Init()
    print("main.lua::init called!")
end

function Update(dt)
    for __, myball in ipairs(objects) do
        myball:draw()
        myball:update(dt)
    end
    DrawRectangleLines(0, 0, boxWidth, boxHeight, 10)
end
