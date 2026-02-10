local state = require("ascii_typer.state")

local M = {}

M.defaults = {
	enabled = true,
}

function M.setup(opts)
	M.options = vim.tbl_deep_extend("force", M.defaults, opts or {})
end

function M.toggle()
	state.active = not state.active
end

return M
