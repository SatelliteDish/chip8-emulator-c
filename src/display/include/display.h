#ifndef DISPLAY_H
#define DISPLAY_H

#include <SDL3/SDL.h>
#include <stddef.h>
#include <stdint.h>

struct display {
  SDL_Window* window;
  uint64_t screen[32]; // 64 bits * 32
};

bool display__init(struct display* d);
bool display__quit(struct display* d);

void display__set_pixel(struct display* d, unsigned char x, unsigned char y);
bool display__draw_sprite(struct display* d, uint8_t x, uint8_t y,
                          uint8_t* sprite, size_t len);
bool display__clear(struct display* d);
bool display__update(struct display* d);

#endif
