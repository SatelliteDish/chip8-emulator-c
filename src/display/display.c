#include "include/display.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_pixels.h>
#include <stdbool.h>

// DISPLAY: 64 x 32A

#define SCREEN_WIDTH 64
#define SCREEN_HEIGHT 32

#define SCREEN_MULT 16

#define SCREEN_TITLE "Chip8"

bool display__init(struct display* d) {
  if (SDL_Init(SDL_INIT_VIDEO) == false) {
    SDL_Log("Could not initialize SDL! Error: %s\n", SDL_GetError());
    return false;
  }

  SDL_Window* window = SDL_CreateWindow(
      SCREEN_TITLE, SCREEN_WIDTH * SCREEN_MULT, SCREEN_HEIGHT * SCREEN_MULT, 0);

  if (window == NULL) {
    SDL_Log("Window could not be created! Error: %s\n", SDL_GetError());
    SDL_Quit();
    return false;
  }
  SDL_Surface* surface = SDL_GetWindowSurface(window);
  if (surface == NULL) {
    SDL_Log("Could not create surface!: Error: %s\n", SDL_GetError());
    SDL_Quit();
    return false;
  }
  SDL_UpdateWindowSurface(window);

  *d = (struct display){
      .window = window,
      .screen = {0},
  };

  return true;
}

bool display__quit(struct display* d) {
  SDL_DestroyWindow(d->window);
  d->window = NULL;

  SDL_Quit();
  return true;
}

SDL_Surface* display__get_surface(struct display d) {
  return SDL_GetWindowSurface(d.window);
}

bool display__set_pixel(struct display* d, uint8_t x, uint8_t y) {
  if (x >= SCREEN_WIDTH || y >= SCREEN_HEIGHT) {
    return false;
  }

  SDL_Surface* surface = display__get_surface(*d);
  if (SDL_MUSTLOCK(surface)) {
    if (!SDL_LockSurface(surface)) {
      return false;
    }
  }

  Uint8* row = (Uint8*)surface->pixels + (y * SCREEN_MULT) * surface->pitch;
  uint64_t x_mask = (long)1 << x;
  bool collision = ((d->screen[y] ^ x_mask) & x_mask) == 0;
  Uint32 color = !collision ? SDL_MapSurfaceRGB(surface, 255, 255, 255)
                            : SDL_MapSurfaceRGB(surface, 0, 0, 0);

  SDL_Rect rect = {.x = x * SCREEN_MULT,
                   .y = y * SCREEN_MULT,
                   .w = SCREEN_MULT,
                   .h = SCREEN_MULT};
  SDL_FillSurfaceRect(surface, &rect, color);
  d->screen[y] = d->screen[y] ^ x_mask;

  if (SDL_MUSTLOCK(surface)) {
    SDL_UnlockSurface(surface);
  }

  return collision;
}

bool display__draw_sprite(struct display* d, uint8_t x, uint8_t y,
                          uint8_t* sprite, size_t len) {
  bool collision = false;
  for (int sr = 0; sr < len; sr++) { // sprite row
    for (int sc = 0; sc < 8; sc++) { // sprite column
      uint8_t mask = 1 << sc;
      if ((sprite[sr] & mask) == mask) {
        if (display__set_pixel(d, 8 - sc - 1 + x, sr + y) && !collision) {
          collision = true;
        }
      }
    }
  }
  return collision;
}

bool display__clear(struct display* d) {
  SDL_Surface* surface = display__get_surface(*d);
  for (uint8_t i = 0; i < SCREEN_HEIGHT; i++) {
    d->screen[i] = 0;
  }
  Uint32 color = SDL_MapSurfaceRGB(
      surface, 0, 0, 0); // Black, empty. Clear would make it hard to see
  return SDL_FillSurfaceRect(surface, NULL, color); // NULL to fill
}

bool display__update(struct display* d) {
  return SDL_UpdateWindowSurface(d->window);
}
