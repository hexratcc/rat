local function a(i, j)
  local ij = i + j - 1
  return 1.0 / (ij * (ij - 1) * 0.5 + i)
end

local function times(x, y, n, transposed)
  for i = 1, n do
    local sum = 0
    for j = 1, n do
      if transposed then sum = sum + a(j, i) * y[j] else sum = sum + a(i, j) * y[j] end
    end
    x[i] = sum
  end
end

local function timestranspose(x, y, t, n)
  times(t, y, n, false)
  times(x, t, n, true)
end

local start = os.clock()
local n = 500
local u, v, t = {}, {}, {}
for i = 1, n do u[i] = 1 end
for _ = 1, 10 do
  timestranspose(v, u, t, n)
  timestranspose(u, v, t, n)
end
local vbv, vv = 0, 0
for i = 1, n do
  vbv = vbv + u[i] * v[i]
  vv = vv + v[i] * v[i]
end
assert(string.format("%.9f", math.sqrt(vbv / vv)) == "1.274224116")
print(string.format("elapsed: %.3f", os.clock() - start))
