#include "display.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_surface.h>
#include <stdbool.h>

// DISPLAY: 64 x 32A

#define SCREEN_WIDTH 64
#define SCREEN_HEIGHT 32

#define SCREEN_MULT 16

#define SCREEN_TITLE "Chip8"

bool Display_Init(SDL_Window** window, SDL_Surface** surface) {
  if (SDL_Init(SDL_INIT_VIDEO) == false) {
    SDL_Log("Could not initialize SDL! Error: %s\n", SDL_GetError());
    return false;
  }

  *window = SDL_CreateWindow(SCREEN_TITLE, SCREEN_WIDTH * SCREEN_MULT,
                             SCREEN_HEIGHT * SCREEN_MULT, 0);
  if (*window == NULL) {
    SDL_Log("Window could not be created! Error: %s\n", SDL_GetError());
    return false;
  }

  *surface = SDL_GetWindowSurface(*window);
  SDL_UpdateWindowSurface(*window);
  return true;
}

bool Display_Quit(SDL_Window** window, SDL_Surface** surface) {
  SDL_DestroyWindow(*window);
  *window = NULL;
  *surface = NULL;
  SDL_Quit();
  return true;
}

void Display_SetPixel(SDL_Surface* surface, unsigned char x, unsigned char y) {
  if (x >= SCREEN_WIDTH || y >= SCREEN_HEIGHT) {
    return;
  }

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

bool Display_DrawSprite(SDL_Surface* surface, unsigned char* sprite,
                        unsigned char len) {
  for (int i = 0; i < len; i++) {
    if ((sprite[i] & 0b10000000) == 0b10000000) {
      Display_SetPixel(surface, 0, i);
    }
    if ((sprite[i] & 0b01000000) == 0b01000000) {
      Display_SetPixel(surface, 1, i);
    }
    if ((sprite[i] & 0b00100000) == 0b00100000) {
      Display_SetPixel(surface, 2, i);
    }
    if ((sprite[i] & 0b00010000) == 0b00010000) {
      Display_SetPixel(surface, 3, i);
    }
  }
  return false;
}

bool Display_Update(SDL_Window* window) {
  return SDL_UpdateWindowSurface(window);
}
