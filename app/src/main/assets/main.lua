-- LUNA2D Android runtime demo
local elapsed = 0

function luna.load()
    elapsed = 0
end

function luna.update(dt)
    elapsed = elapsed + dt
end

function luna.draw()
    luna.graphics.clear(0.035, 0.035, 0.06, 1)
    local pulse = 0.5 + math.sin(elapsed * 2) * 0.15
    luna.graphics.setColor(1, 0.82, 0.22, 1)
    luna.graphics.rectangle("fill", 40, 80, 220 + pulse * 60, 18)
end
