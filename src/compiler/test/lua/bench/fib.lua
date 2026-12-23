local function fib(n)
  if n < 2 then return n end
  return fib(n - 1) + fib(n - 2)
end

local start = os.clock()
assert(fib(34) == 5702887)
print(string.format("elapsed: %.3f", os.clock() - start))
