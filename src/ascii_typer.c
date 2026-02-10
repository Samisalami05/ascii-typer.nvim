#include <lua.h>
#include <lauxlib.h>
#include <stdint.h>
#include "freetype/freetype.h"
#include "glyph.h"

static FT_Library library;
static FT_Face face;

static uint8_t initailized = 0;

static int init(lua_State *L) {
	char* font = "/home/samisalami/.local/share/fonts/JetBrainsMonoNerdFontMono-Regular.ttf";

	int error = FT_Init_FreeType(&library);
	if (error)
		return luaL_error(L, "Failed to initialize freetype\n");

	error = FT_New_Face(library, font, 0, &face);
	if (error == FT_Err_Unknown_File_Format) {
		return luaL_error(L, "Could not read font %s : Invalid file format\n", font);
	}
	else if (error)
		return luaL_error(L, "Could not read font %s : File does not exist\n", font);

	error = FT_Set_Pixel_Sizes(face, 24, 12);
	if (error)
		return luaL_error(L, "Failed to set pixel size\n");

	initailized = 1;

	return 0;
}

static int duplicate_char(lua_State *L) {
	const char *str = luaL_checkstring(L, 1);

	if (!initailized) {
		init(L);
	}

	//for (int i = 0; i < strlen(str); i++) {}

	char c = str[0];
	FT_UInt glyph_index = FT_Get_Char_Index(face, c);

	int error = FT_Load_Glyph(face, glyph_index, FT_LOAD_DEFAULT);
	if (error) {
		return luaL_error(L, "Failed to load glyph for characther %c\n", c);
	}

	error = FT_Render_Glyph(face->glyph, FT_RENDER_MODE_NORMAL);
	if (error) {
		return luaL_error(L, "Failed to render glyph for characther %c\n", c);
	}


	glyph g;
	glyph_init(&g, &face->glyph->bitmap);
	lua_pushlstring(L, (char*)g.data, g.width * g.height);
	glyph_deinit(g);

	lua_pushinteger(L, g.width);
	lua_pushinteger(L, g.height);

	return 3;
}

/*
static int load_font(lua_State *L) {
	const char *path = luaL_checkstring(L, 1);

	return 0;
}
*/

int luaopen_ascii_typer_native(lua_State *L) {
	luaL_Reg funcs[] = {
		{ "duplicate_char", duplicate_char },
		{ NULL, NULL }
	};

	luaL_newlib(L, funcs);
	return 1;
}
