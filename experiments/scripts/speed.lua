-- The same work as in samples/speed.ridge, to compare with a widely used script language.
local function fib(n)
    if n < 2 then return n end
    return fib(n - 1) + fib(n - 2)
end

local function sort()
    local numbers = {}
    for i = 1, 1000000 do numbers[i] = 1 end
    local result = 0
    for i = 2, 999999 do
        if numbers[i + 1] == 1 then
            result = result + 1
            local next_ = i + i
            while next_ < 1000000 do
                numbers[next_ + 1] = 0
                next_ = next_ + i
            end
        end
    end
    return result
end

local function waves(step)
    local x, total = 0.0, 0.0
    for _ = 1, 3000000 do
        x = x * 0.999 + 0.5
        if x > 400 then x = x - 300 end
        total = total + x * step
    end
    return total
end

for _, each in ipairs({ { "fibonacci", function() return fib(32) end }, { "sort", sort }, { "waves", function() return waves(0.01) end } }) do
    local best = 1e9
    for _ = 1, 5 do
        local start = os.clock()
        each[2]()
        best = math.min(best, (os.clock() - start) * 1000)
    end
    print(string.format("%s: Lua %.1f ms", each[1], best))
end
