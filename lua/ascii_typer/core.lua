local state = require("ascii_typer.state")
local native = require("ascii_typer.native")

local M = {}

local function pixel_to_char(pixel)
    if pixel == 0 then
        return " "  -- GLYPH_PIXEL_EMPTY
    elseif pixel == 1 then
        return "█"  -- GLYPH_PIXEL_FULL
    elseif pixel == 2 then
        return "▀"  -- GLYPH_PIXEL_TOP
    elseif pixel == 3 then
        return "▄"  -- GLYPH_PIXEL_BOTTOM
    else
        return "?"  -- fallback
    end
end

local function insert_glyph(buffer, width, height, line_nr)
    local lines = {}
    for row = 0, height-1 do
        local line = {}
        for col = 0, width-1 do
            local idx = row * width + col + 1
            local pixel = string.byte(buffer, idx)
            table.insert(line, pixel_to_char(pixel))
        end
        table.insert(lines, table.concat(line))
    end
    vim.api.nvim_buf_set_lines(0, line_nr, line_nr, true, lines)
end

-- merge a glyph horizontally into the current buffer
local function insert_glyph_horizontal(buffer, width, height, cursor_line, cursor_col)
    local bufnr = 0  -- current buffer

	local total_lines = vim.api.nvim_buf_line_count(bufnr)

    -- get existing lines where the glyph will go
    local lines = vim.api.nvim_buf_get_lines(bufnr, cursor_line, cursor_line + height, true)

    -- ensure lines table has enough rows
    for i = #lines + 1, height do
        lines[i] = ""
    end

    -- for each row, append glyph
    for y = 1, height do
        local line = lines[y]
        for x = 1, width do
            local pixel = string.byte(buffer, (y - 1) * width + x)
            local char = pixel_to_char(pixel)
            line = line .. char
        end
        lines[y] = line
    end

    -- set updated lines back to buffer
    vim.api.nvim_buf_set_lines(bufnr, cursor_line, cursor_line + height, true, lines)
end

function M.on_char()
	if not state.active then
		return
	end

	local ch = vim.v.char

	-- only duplicate printable characters
	if not ch:match("%g") then
		return
	end

	vim.schedule(function()
		-- safe to insert buffer here
		local buffer, width, height = native.duplicate_char(ch)
		local cursor = vim.api.nvim_win_get_cursor(0) -- {line, col}
        local line_nr = cursor[1] - 1 -- Lua 0-indexed
		insert_glyph_horizontal(buffer, width, height, line_nr + 1)
	end)
end

return M
