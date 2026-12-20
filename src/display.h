#ifndef DISPLAY_H
#define DISPLAY_H

#include <SDL3/SDL.h>

bool Display_Init(SDL_Window** window, SDL_Surface** surface);
bool Display_Quit(SDL_Window** window, SDL_Surface** surface);

void Display_SetPixel(SDL_Surface* surface, unsigned char x, unsigned char y);
bool Display_Update(SDL_Window* window);
bool Display_DrawSprite(SDL_Surface* surface, unsigned char* sprite,
                        unsigned char len);

#endif
