local function make(depth)
  if depth == 0 then return {} end
  depth = depth - 1
  return {make(depth), make(depth)}
end

local function count(tree)
  if not tree[1] then return 1 end
  return 1 + count(tree[1]) + count(tree[2])
end

local start = os.clock()
local maxdepth = 15
local longlived = make(maxdepth)
local total = 0
for depth = 4, maxdepth, 2 do
  local iterations = 1 << (maxdepth - depth + 4)
  for _ = 1, iterations do
    total = total + count(make(depth))
  end
end
total = total + count(longlived)
assert(total == 6313311)
print(string.format("elapsed: %.3f", os.clock() - start))
