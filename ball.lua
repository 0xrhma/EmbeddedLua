local ball = {}
ball.__index = ball

function ball:new(x, y, vx, vy, bwidth, bheight, color)
    local self = setmetatable({}, ball)
    self.posx = x or 0
    self.posy = y or 0
    self.velx = vx or 0
    self.vely = vy or 0
    self.bwid = bwidth
    self.bhei = bheight
    self.size = 5
    self.color = color
    return self
end

function ball:update(dt)
    self.posx = self.posx + self.velx * dt
    self.posy = self.posy + self.vely * dt
    if self.posx < 0 then
        self.posx = 0
        self.velx = -self.velx
    elseif self.posx + self.size > self.bwid then
        self.posx = self.bwid - self.size
        self.velx = -self.velx
    end
    if self.posy < 0 then
        self.posy = 0
        self.vely = -self.vely
    elseif self.posy + self.size > self.bhei then
        self.posy = self.bhei - self.size
        self.vely = -self.vely
    end
end

function ball:getPosition()
    return self.posx, self.posy
end

function ball:draw()
    return DrawSquare(self.posx, self.posy, self.size, self.color)
end

return ball
