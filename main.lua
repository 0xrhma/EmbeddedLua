local boxWidth = 600
local boxHeight = 400

local ball = require('ball')

local myball = ball.new(100, 100, 120, 120, boxWidth, boxHeight)

function Init()
    print("main.lua::init called!")
end

function Update(dt)
    myball:update(dt)
    myball:draw()
    DrawRectangleLines(0, 0, boxWidth, boxHeight, 2)
end
