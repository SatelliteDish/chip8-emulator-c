#ifndef DISPLAY_H
#define DISPLAY_H

#include <SDL3/SDL.h>

bool Display_Init(SDL_Window *window, SDL_Surface *surface);
bool Display_Quit(SDL_Window *window, SDL_Surface *surface);

#endif
