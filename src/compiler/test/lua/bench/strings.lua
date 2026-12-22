local start = os.clock()
local rounds = 1000
local words = {}
for i = 1, 2000 do
  words[i] = string.format("w%05d", (i * 7919) % 10007)
end
local text = table.concat(words, " ")
local hash = 0
for round = 1, rounds do
  local upper = text:upper()
  local swapped = upper:gsub("W(%d+)", "%1w")
  local digits = 0
  for number in swapped:gmatch("%d+") do
    digits = digits + #number
  end
  local first = swapped:find(string.format("%05d", (round * 31) % 10007), 1, true) or 0
  local parts = {}
  for i = 1, 200 do
    parts[i] = string.rep(string.char(97 + (i + round) % 26), i % 7) .. i
  end
  local joined = table.concat(parts, ",")
  hash = (hash * 31 + digits + first + #joined + joined:byte(round % #joined + 1)) % 1000000007
end
assert(hash == 35172797)
print(string.format("elapsed: %.3f", os.clock() - start))
