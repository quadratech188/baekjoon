---@param match string
local function mk_plain(match)
	---@param i string
	return function (i)
		if i == '0' then
			return match
		end
		return i .. match
	end
end

---@param match string
local function mk_mul(match)
	---@param i string
	return function (i)
		return tostring(tonumber(i) * tonumber(match))
	end
end

---@param match string
local function mk_div(match)
	---@param i string
	return function (i)
		return tostring(tonumber(i) // tonumber(match))
	end
end

---@param a string
---@param b string
local function mk_sub(a, b)
	---@param i string
	return function (i)
		local ret = i:gsub(a, b)
		return ret
	end
end

local function mk_oct()
	---@param i string
	return function (i)
		return ('%o'):format(i)
	end
end

local function mk_bksp()
	---@param i string
	return function (i)
		if i:len() == 1 then
			return '0'
		end
		return i:sub(1, i:len() - 1)
	end
end

-- print(mk_plain('3')('0'))
-- print(mk_plain('3')('3'))
-- print(mk_mul('11')('0'))
-- print(mk_mul('11')('123'))
-- print(mk_div('7')('118'))
-- print(mk_div('7')('16'))
-- print(mk_sub('1', '8')('101'))
-- print(mk_sub('0', '8')('0'))
-- print(mk_oct()('123'))
-- print(mk_oct()('173'))
-- print(mk_bksp()('26'))
-- print(mk_bksp()('2'))
-- print(mk_bksp()('0'))

---@type table<string, fun(string): fun(string): string>
local mk_btn = {
	['%d+'] = mk_plain,
	['%*(%d+)'] = mk_mul,
	['%/(%d+)'] = mk_div,
	['(%d+)%-%>(%d+)'] = mk_sub,
	['oct'] = mk_oct,
	['bksp'] = mk_bksp
}

---@type table<string, fun(string): string>
local buttons = {}

local button_strs = io.read()

for button_str in string.gmatch(button_strs, '%[(.-)%]') do
	for pattern, mk in pairs(mk_btn) do
		if button_str:match('^' .. pattern .. '$') then
			buttons[button_str] = mk(button_str:match('^' .. pattern .. '$'))
		end
	end
end

local current = {['0'] = true}

--[[
for _ = 1, 3 do
	local next = {}
	for val, _ in pairs(current) do
		for k, f in pairs(buttons) do
			print(k, val, f(val))
			next[f(val)] = true
		end
	end

	for v, _ in pairs(next) do
		current[v] = true
	end
end

local sum = 0
for v, _ in pairs(current) do sum = sum + tonumber(v) end
print(sum)
]]--

---@param i string
local function explore(i)
	for _, f in pairs(buttons) do
		local ret = f(i)
		if ret:len() <= 4 and current[ret] ~= true then
			current[ret] = true
			explore(ret)
		end
	end
end

explore('0')

local sum = 0
for v, _ in pairs(current) do sum = sum + tonumber(v) end
print(sum)
