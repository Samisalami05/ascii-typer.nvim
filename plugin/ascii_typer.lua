if vim.g.loaded_asciityper then
	return
end
vim.g.loaded_asciityper = true

vim.api.nvim_create_autocmd("InsertCharPre", {
	callback = function()
		if vim.o.paste then
			-- TODO: Handle paste
			return
		end
		require("ascii_typer.core").on_char()
	end,
})

vim.api.nvim_create_user_command('ATToggle', function ()
	require("ascii_typer").toggle()
end, {})
