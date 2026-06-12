#ifndef RASTERIZER
#define RASTERIZER
#include <assert.h>
#include <stdio.h>

#define DISPLAY_IMPLEMENTATION
#include "display.h"

typedef struct {
	vec2_t vec;
	color_t col;
	uint32_t depth;
} point2_t;

#define MAX(a,b) \
    ({ typeof (a) _a = (a); \
        typeof (b) _b = (b); \
        _a > _b ? _a : _b; })
#define MIN(a,b) \
    ({ typeof (a) _a = (a); \
        typeof (b) _b = (b); \
        _a < _b ? _a : _b; })

bool is_top_left(vec2_t v);
void fill_triangle_zbuffer(point2_t vi0, point2_t vi1, point2_t vi2);
void fill_triangle_framebuffer(point2_t vi0, point2_t vi1, point2_t vi2);


#ifdef RASTERIZER_IMPLEMENTATION
bool is_top_left(vec2_t v){
	bool is_top_edge = (v.y == 0 && v.x > 0);
	bool is_side_edge = (v.y < 0);
	return is_top_edge || is_side_edge;
}
void fill_triangle_zbuffer(point2_t vi0, point2_t vi1, point2_t vi2)
{
	int min_x = (int)MIN(MIN(vi0.vec.x, vi1.vec.x), vi2.vec.x);
	int max_x = (int)MAX(MAX(vi0.vec.x, vi1.vec.x), vi2.vec.x);
	int min_y = (int)MIN(MIN(vi0.vec.y, vi1.vec.y), vi2.vec.y);
	int max_y = (int)MAX(MAX(vi0.vec.y, vi1.vec.y), vi2.vec.y);

	if (min_y > SCREEN_HEIGHT || min_x > SCREEN_WIDTH)
		return;
	max_x = (max_x > SCREEN_WIDTH)?SCREEN_WIDTH-1:max_x;
	max_y = (max_y > SCREEN_HEIGHT)?SCREEN_HEIGHT-1:max_y;

	vec2_t v0 = sub_vec(vi1.vec, vi0.vec);
	vec2_t v1 = sub_vec(vi2.vec, vi1.vec);
	vec2_t v2 = sub_vec(vi0.vec, vi2.vec);

	static uint8_t ammount=0; ammount++;
	int tl0 = is_top_left(v0) ? 0 : ((ammount%100 < 50)? -1 : 1);
	int tl1 = is_top_left(v1) ? 0 : ((ammount%100 < 50)? -1 : 1);
	int tl2 = is_top_left(v2) ? 0 : ((ammount%100 < 50)? -1 : 1);
	printf("%d\n", ((ammount%100 < 50)? -1 : 1));
	fflush(stdout);

	float tot_area = cross(sub_vec(vi2.vec, vi0.vec), sub_vec(vi1.vec, vi0.vec));

	for (int y = min_y; y <= max_y; y++)
	for (int x = min_x; x <= max_x; x++){

		vec2_t v = {x, y};
		vec2_t p0 = sub_vec(v, vi0.vec);
		vec2_t p1 = sub_vec(v, vi1.vec);
		vec2_t p2 = sub_vec(v, vi2.vec);
		int w0 = (int)cross(p0, v0) - tl0;
		int w1 = (int)cross(p1, v1) - tl1;
		int w2 = (int)cross(p2, v2) - tl2;

		if (w0 >= 0 && w1 >= 0 && w2 >= 0) {
			float alpha = ((float)w1)/tot_area, beta = ((float)w2)/tot_area, gamma = ((float)w0)/tot_area;
			uint32_t z = (uint32_t) ((alpha)*vi0.depth + (beta)*vi1.depth + (gamma)*vi2.depth)*10;
			uint32_t col = 0x00000000;
			col = ( col |0xFF) << 8;
			col = ( col | z  ) << 8;
			col = ( col | z  ) << 8;
			col = ( col | z  );
			if (col > zbuffer[(y * SCREEN_WIDTH) + x]){
				put_pixel_zbuffer(x, y, col);
			}
		}
	}
}

void fill_triangle_framebuffer_color(point2_t vi0, point2_t vi1, point2_t vi2)
{

	int min_x = (int)MIN(MIN(vi0.vec.x, vi1.vec.x), vi2.vec.x);
	int max_x = (int)MAX(MAX(vi0.vec.x, vi1.vec.x), vi2.vec.x);
	int min_y = (int)MIN(MIN(vi0.vec.y, vi1.vec.y), vi2.vec.y);
	int max_y = (int)MAX(MAX(vi0.vec.y, vi1.vec.y), vi2.vec.y);

	if (min_y > SCREEN_HEIGHT || min_x > SCREEN_WIDTH)
		return;
	max_x = (max_x > SCREEN_WIDTH)?SCREEN_WIDTH-1:max_x;
	max_y = (max_y > SCREEN_HEIGHT)?SCREEN_HEIGHT-1:max_y;

	vec2_t v0 = sub_vec(vi1.vec, vi0.vec);
	vec2_t v1 = sub_vec(vi2.vec, vi1.vec);
	vec2_t v2 = sub_vec(vi0.vec, vi2.vec);

	int tl0 = is_top_left(v0) ? 1 : 0;
	int tl1 = is_top_left(v1) ? 1 : 0;
	int tl2 = is_top_left(v2) ? 1 : 0;

	float tot_area = cross(sub_vec(vi2.vec, vi0.vec), sub_vec(vi1.vec, vi0.vec));

	for (int y = min_y; y <= max_y; y++)
	for (int x = min_x; x <= max_x; x++){
		if (x > SCREEN_WIDTH || y > SCREEN_HEIGHT)
			continue;

		vec2_t v = {x, y};
		vec2_t p0 = sub_vec(v, vi0.vec);
		vec2_t p1 = sub_vec(v, vi1.vec);
		vec2_t p2 = sub_vec(v, vi2.vec);
		int w0 = (int)cross(p0, v0) - tl0;
		int w1 = (int)cross(p1, v1) - tl1;
		int w2 = (int)cross(p2, v2) - tl2;

		if (w0 >= 0 && w1 >= 0 && w2 >= 0) {
			float alpha = ((float)w1)/tot_area, beta = ((float)w2)/tot_area, gamma = ((float)w0)/tot_area;
			uint8_t b = (uint8_t) ((alpha)*vi0.col.b + (beta)*vi1.col.b + (gamma)*vi2.col.b);
			uint8_t g = (uint8_t) ((alpha)*vi0.col.g + (beta)*vi1.col.g + (gamma)*vi2.col.g);
			uint8_t r = (uint8_t) ((alpha)*vi0.col.r + (beta)*vi1.col.r + (gamma)*vi2.col.r);
			uint32_t z = (uint32_t) ((alpha)*vi0.depth + (beta)*vi1.depth + (gamma)*vi2.depth);

			uint32_t z_col = 0x00000000;
			z_col = ( z_col |0xFF) << 8;
			z_col = ( z_col | z  ) << 8;
			z_col = ( z_col | z  ) << 8;
			z_col = ( z_col | z  );

			if (z_col > zbuffer[(y * SCREEN_WIDTH) + x]){

				put_pixel_zbuffer(x, y, z_col);

				uint32_t col = 0x00000000;
				col = ( col |0xFF) << 8;
				col = ( col | b  ) << 8;
				col = ( col | g  ) << 8;
				col = ( col | r  );

				put_pixel(x, y, col);
			}
		}
	}
}
#endif

#endif
