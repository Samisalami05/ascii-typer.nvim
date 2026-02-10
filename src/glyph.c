#include "glyph.h"
#include <stdlib.h>

#define SMOOTHING_RANGE 1
#define THICKNESS 200

typedef struct {
	uint16_t top;
	uint16_t middle;
	uint16_t bottom;
} neighbors;

static neighbors pixel_neighbors(const FT_Bitmap* bitmap, int x, int y) {
	neighbors neighbors = { 0 };

	for (int dy = -SMOOTHING_RANGE; dy <= SMOOTHING_RANGE; dy++) {
		for (int dx = -SMOOTHING_RANGE; dx <= SMOOTHING_RANGE; dx++) {
			if (y + dy < 0 || y + dy >= bitmap->rows) continue;
			if (x + dx < 0 || x + dx >= bitmap->width) continue;
			if (dx == 0 && dy == 0) continue;
			if (dy == 0) {
				neighbors.middle += bitmap->buffer[(y + dy) * bitmap->pitch + x + dx] > 0 ? 1 : 0;
			}
			else if (dy < 0) {
				neighbors.top += bitmap->buffer[(y + dy) * bitmap->pitch + x + dx] > 0 ? 1 : 0;
			}
			else {
				neighbors.bottom += bitmap->buffer[(y + dy) * bitmap->pitch +x + dx] > 0 ? 1 : 0;
			}
		}
	}

	return neighbors;
}

void glyph_init(glyph* g, const FT_Bitmap* bitmap) {
    if (bitmap->pixel_mode != FT_PIXEL_MODE_GRAY) {
        fprintf(stderr, "unsupported pixel mode %d\n", bitmap->pixel_mode);
        return;
    }

	g->width = bitmap->width;
	g->height = bitmap->rows;
	g->data = malloc(sizeof(glyph_pixel) * bitmap->width * bitmap->rows);
	
    for (int y = 0; y < bitmap->rows; y++) {
        unsigned char* row = bitmap->buffer + y * bitmap->pitch;

        for (int x = 0; x < bitmap->width; x++) {
            unsigned char v = row[x];
			if (v <= 255 - THICKNESS) {
				g->data[y * bitmap->width + x] = GLYPH_PIXEL_EMPTY;
				continue;
			}
			if (v >= 128) {
				g->data[y * bitmap->width + x] = GLYPH_PIXEL_FULL;
				continue;
			}
			
			neighbors n = pixel_neighbors(bitmap, x, y);		
			
			if (n.top > n.bottom + n.middle)
				g->data[y * bitmap->width + x] = GLYPH_PIXEL_TOP;
			else if (n.bottom > n.top + n.middle)
				g->data[y * bitmap->width + x] = GLYPH_PIXEL_BOTTOM;
			else 
				g->data[y * bitmap->width + x] = GLYPH_PIXEL_FULL;
        }
    }
}

void glyph_deinit(glyph g) {
	free(g.data);
}

void glyph_print(const glyph g) {
	for (int y = 0; y < g.height; y++) {
		for (int x = 0; x < g.width; x++) {
			switch (g.data[y * g.width + x]) {
				case GLYPH_PIXEL_EMPTY: putchar(' '); break;
				case GLYPH_PIXEL_FULL: printf("█"); break;
				case GLYPH_PIXEL_TOP: printf("▀"); break;
				case GLYPH_PIXEL_BOTTOM: printf("▄"); break;
			}
		}
		putchar('\n');
	}
}
