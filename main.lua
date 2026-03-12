x = 100
y = 100

vx = 120
vy = 120

size = 5


colliderWidth = 600
colliderHeight = 400

function init()
    print("Lua init called")
end

padding = 0

function update(dt)
    x = x + vx * dt
    y = y + vy * dt

    if x < 0 then
        x = 0
        vx = -vx
    elseif x + size > colliderWidth then
        x = colliderWidth - size
        vx = -vx
    end

    if y < 0 then
        y = 0
        vy = -vy
    elseif y + size > colliderHeight then
        y = colliderHeight - size
        vy = -vy
    end

    drawSquare(x, y, size, white)
    drawSquare(0, 0, 100, green);
    drawRectangleLines(
        padding, padding, colliderWidth - padding, colliderHeight - padding, blue
    )
    drawSquare(mouseX_world, mouseY_world, 10, red);
end
