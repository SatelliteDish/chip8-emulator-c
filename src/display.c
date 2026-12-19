#include "display.h"
#include <SDL3/SDL.h>
#include <stdbool.h>

// DISPLAY: 64 x 32A


#define SCREEN_WIDTH 64
#define SCREEN_HEIGHT 32

#define SCREEN_TITLE "Chip8"

bool Display_Init(SDL_Window* window, SDL_Surface* surface) {
    if(SDL_Init(SDL_INIT_VIDEO) == 0) {
      SDL_Log("Could not initialize SDL! Error: %s\n", SDL_GetError());
      return false;
    } else {
      window = SDL_CreateWindow(SCREEN_TITLE, SCREEN_WIDTH, SCREEN_HEIGHT, 0);
      if (window == NULL) {
        SDL_Log("Window could not be created! Error: %s\n", SDL_GetError());
        return false;
      } else {
        surface = SDL_GetWindowSurface(window);
        SDL_UpdateWindowSurface(window);
      }
    }
  return true;
}

bool Display_Quit(SDL_Window* window, SDL_Surface* surface) {
  SDL_DestroyWindow(window);
  window = NULL;
  surface = NULL;
  SDL_Quit();
  return true;
}
