#ifndef DISPLAY_H
#define DISPLAY_H

#include <SDL2/SDL.h>
#include <stdbool.h>
#include <stdint.h>

//#define SCREEN_WIDTH (128)
//#define SCREEN_HEIGHT (128)
#define SCREEN_WIDTH (800)
#define SCREEN_HEIGHT (800)

#define FPS 60
#define FRAME_BUDGET 1000/FPS

int process_input(void);

bool create_window(void);
void destroy_window(void);

void limit_framerate(void);

void clear_framebuffer(uint32_t color);
void render_framebuffer(void);
void clear_zbuffer(uint32_t color);
void render_zbuffer(void);

void put_pixel(uint32_t x, uint32_t y, uint32_t pixel);
void put_pixel_zbuffer(uint32_t x, uint32_t y, uint32_t pixel);

#ifdef DISPLAY_IMPLEMENTATION
static SDL_Window* window;
static SDL_Renderer* renderer;
static SDL_Texture* framebuffer_texture;

static uint32_t* framebuffer;
static uint32_t* zbuffer;


const uint16_t window_width = 800;
const uint16_t window_height = 800;

static uint64_t ticks_per_sec;
static uint64_t current_time = 0;


bool create_window(void) {
	if (SDL_Init(SDL_INIT_EVERYTHING)){ 
		printf("SDL_ERROR: %s\n", SDL_GetError()); 
		return false;
	}

	if (!(window = SDL_CreateWindow("rasterizer",
				SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
				window_width, window_height, 0))){
		printf("SDL_ERROR: %s\n", SDL_GetError());
		return false;
	}

	if (!(renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_PRESENTVSYNC|SDL_RENDERER_ACCELERATED))){
		printf("SDL_ERROR: %s\n", SDL_GetError());
		return false;
	}

	framebuffer = (uint32_t*)malloc(SCREEN_WIDTH * SCREEN_HEIGHT * sizeof(uint32_t));
	zbuffer = (uint32_t*)malloc(SCREEN_WIDTH * SCREEN_HEIGHT * sizeof(uint32_t));

	framebuffer_texture = SDL_CreateTexture(
			renderer, 
			SDL_PIXELFORMAT_RGBA32, 
			SDL_TEXTUREACCESS_STREAMING, 
			SCREEN_WIDTH, SCREEN_HEIGHT);

	ticks_per_sec = SDL_GetPerformanceFrequency();
	return true;
}

void destroy_window(void) 
{
	free(framebuffer);
	SDL_DestroyTexture(framebuffer_texture);
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
}

void limit_framerate(void)
{
	static uint64_t last_time = 0;
	current_time = SDL_GetPerformanceCounter();
	double delta = (double)(current_time - last_time) * 1000.0 / ticks_per_sec;
	if (delta < FRAME_BUDGET && delta > 0)
		SDL_Delay(FRAME_BUDGET - delta);
	last_time = current_time;
}
void clear_zbuffer(uint32_t color)
{
	uint32_t zbuffer_size = SCREEN_WIDTH*SCREEN_HEIGHT;
	for (uint32_t i = 0; i < zbuffer_size; i++)
		zbuffer[i] = color;
}

void clear_framebuffer(uint32_t color)
{
	uint32_t framebuffer_size = SCREEN_WIDTH*SCREEN_HEIGHT;
	for (uint32_t i = 0; i < framebuffer_size; i++)
		framebuffer[i] = color;
}

void put_pixel(uint32_t x, uint32_t y, uint32_t pixel)
{
	if (x >= SCREEN_WIDTH || y >= SCREEN_HEIGHT)
		return;
	framebuffer[(y * SCREEN_WIDTH) + x] = pixel;
}

void put_pixel_zbuffer(uint32_t x, uint32_t y, uint32_t pixel)
{
	if (x >= SCREEN_WIDTH || y >= SCREEN_HEIGHT)
		return;
	zbuffer[(y * SCREEN_WIDTH) + x] = pixel;
}

void render_zbuffer(void)
{
	if (SDL_UpdateTexture(framebuffer_texture, 
			NULL, 
			zbuffer, 
			(int)(SCREEN_WIDTH*sizeof(uint32_t))))
		printf("RenderFramebuffer: %s\n", SDL_GetError());
	SDL_RenderCopy(renderer, framebuffer_texture, NULL, NULL);
	SDL_RenderPresent(renderer);
}

void render_framebuffer(void)
{
	if (SDL_UpdateTexture(framebuffer_texture, 
			NULL, 
			framebuffer, 
			(int)(SCREEN_WIDTH*sizeof(uint32_t))))
		printf("RenderFramebuffer: %s\n", SDL_GetError());
	SDL_RenderCopy(renderer, framebuffer_texture, NULL, NULL);
	SDL_RenderPresent(renderer);
}
#endif

#endif
