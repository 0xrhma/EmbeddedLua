x = 100
y = 100

vx = 120
vy = 120

size = 30

function init()
    print("Lua init called")
end

padding = 10

function update(dt)
    x = x + vx * dt
    y = y + vy * dt

    if x < 0 then
        x = 0
        vx = -vx
    elseif x + size > windowWidth then
        x = windowWidth - size
        vx = -vx
    end

    if y < 0 then
        y = 0
        vy = -vy
    elseif y + size > windowHeight then
        y = windowHeight - size
        vy = -vy
    end

    drawSquare(x, y, size)
    drawRectangleLines(padding, padding, windowWidth-padding, windowHeight-padding)
    drawSquare(mouseX, mouseY, 10);
end