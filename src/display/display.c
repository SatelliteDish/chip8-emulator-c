#include "display.h"
#include <SDL3/SDL.h>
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

  d->window = SDL_CreateWindow(SCREEN_TITLE, SCREEN_WIDTH * SCREEN_MULT,
                               SCREEN_HEIGHT * SCREEN_MULT, 0);
  if (d->window == NULL) {
    SDL_Log("Window could not be created! Error: %s\n", SDL_GetError());
    return false;
  }
  SDL_Surface* surface = SDL_GetWindowSurface(d->window);
  if (surface == NULL) {
    SDL_Log("Could not create surface!: Error: %s\n", SDL_GetError());
    return false;
  }

  SDL_UpdateWindowSurface(d->window);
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

void display__set_pixel(struct display d, unsigned char x, unsigned char y) {
  if (x >= SCREEN_WIDTH || y >= SCREEN_HEIGHT) {
    return;
  }

  SDL_Surface* surface = display__get_surface(d);
  if (SDL_MUSTLOCK(surface)) {
    if (!SDL_LockSurface(surface)) {
      return;
    }
  }

  Uint32 color = SDL_MapSurfaceRGB(surface, 255, 255, 255); // White
  SDL_Rect rect = {.x = x * SCREEN_MULT,
                   .y = y * SCREEN_MULT,
                   .w = SCREEN_MULT,
                   .h = SCREEN_MULT};
  SDL_FillSurfaceRect(surface, &rect, color);

  if (SDL_MUSTLOCK(surface)) {
    SDL_UnlockSurface(surface);
  }

  return;
}

bool display__draw_sprite(struct display d, unsigned char* sprite, size_t len) {
  uint8_t flag0 = 1 << 7;
  uint8_t flag1 = 1 << 6;
  uint8_t flag2 = 1 << 5;
  uint8_t flag3 = 1 << 4;
  for (int i = 0; i < len; i++) {
    if ((sprite[i] & flag0) == flag0) {
      display__set_pixel(d, 0, i);
    }
    if ((sprite[i] & flag1) == flag1) {
      display__set_pixel(d, 1, i);
    }
    if ((sprite[i] & flag2) == flag2) {
      display__set_pixel(d, 2, i);
    }
    if ((sprite[i] & flag3) == flag3) {
      display__set_pixel(d, 3, i);
    }
  }
  return false;
}

bool display__clear(struct display d) {
  SDL_Surface* surface = display__get_surface(d);
  Uint32 color = SDL_MapSurfaceRGB(
      surface, 0, 0, 0); // Black, empty. Clear would make it hard to see
  return SDL_FillSurfaceRect(surface, NULL, color); // NULL to fill
}

bool display__update(struct display d) {
  return SDL_UpdateWindowSurface(d.window);
}
