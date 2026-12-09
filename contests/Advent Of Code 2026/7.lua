local connection_info = {}

local function add_info(name, info)
	if connection_info[name] == nil then
		connection_info[name] = {}
	end

	connection_info[name][#connection_info[name] + 1] = info
end

for line in io.lines() do
	local name, x, y = line:match('^(%a-) is at (%d-),(%d-)$')
	if name then
		add_info(name, {
			type = 'absolute',
			x = tonumber(x),
			y = tonumber(y)
		})
		goto continue
	end

	local name, x, y, from = line:match('^(%a-) is ([-+]%d-),([-+]%d-) from (%a-)$')
	if name then
		add_info(name, {
			type = 'relative',
			x = tonumber(x),
			y = tonumber(y),
			from = from
		})
		add_info(from, {
			type = 'relative',
			x = -tonumber(x),
			y = -tonumber(y),
			from = name
		})
		goto continue
	end

	local name, x, y = line:match('^(%a-) is between (%a-) and (%a-)$')
	if name then
		add_info(name, {
			type = 'between',
			x = x,
			y = y
		})
		add_info(x, {
			type = 'extend',
			x = y,
			y = name
		})
		add_info(y, {
			type = 'extend',
			x = x,
			y = name
		})
		goto continue
	end

	error('failed to match')

	::continue::
end

local positions = {}

local changed = true
while changed do
	changed = false
	for name, infos in pairs(connection_info) do
		if positions[name] ~= nil then
			goto continue
		end

		for _, info in pairs(infos) do
			if info.type == 'absolute' then
				positions[name] = {x = info.x, y = info.y}
				changed = true
			elseif info.type == 'relative' then
				if positions[info.from] ~= nil then
					local other_pos = positions[info.from]
					positions[name] = {
						x = info.x + other_pos.x,
						y = info.y + other_pos.y
					}
					changed = true
				end
			elseif info.type == 'between' then
				if positions[info.x] ~= nil and positions[info.y] ~= nil then
					positions[name] = {
						x = (positions[info.x].x + positions[info.y].x) / 2,
						y = (positions[info.x].y + positions[info.y].y) / 2,
					}
					changed = true
				end
			else
				if positions[info.x] ~= nil and positions[info.y] ~= nil then
					positions[name] = {
						x = 2 * positions[info.x].x - positions[info.y].x,
						y = 2 * positions[info.x].y - positions[info.y].y
					}
					changed = true
				end
			end
		end
		::continue::
	end
end

for k, v in pairs(positions) do
	print(k, v.x, v.y)
end
