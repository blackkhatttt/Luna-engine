function luna.load()
    x = 80
end

function luna.update(dt)
    x = x + 35 * dt
    if x > 650 then x = 80 end
end

function luna.draw()
    luna.graphics.clear(0.035, 0.045, 0.08, 1)
    luna.graphics.setColor(0.35, 0.8, 1, 1)
    luna.graphics.rectangle("fill", x, 190, 150, 100)
    luna.graphics.setColor(1, 1, 1, 1)
    luna.graphics.rectangle("line", x - 8, 182, 166, 116)
end
