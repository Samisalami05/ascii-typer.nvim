#ifndef GLYPH_H
#define GLYPH_H

#include "ft2build.h"
#include FT_FREETYPE_H
#include <stdint.h>

typedef enum {
	GLYPH_PIXEL_EMPTY,
	GLYPH_PIXEL_FULL,
	GLYPH_PIXEL_TOP,
	GLYPH_PIXEL_BOTTOM,
} glyph_pixel;

typedef struct {
	uint32_t width;
	uint32_t height;
	uint8_t* data;
} glyph;

void glyph_init(glyph* g, const FT_Bitmap* bitmap);
void glyph_deinit(glyph g);
void glyph_print(const glyph g);

#endif
