#include "display/display.h"
#include "input/input.h"
#include "memory/ram.h"
#include "stack.h"
#include "timer/timer.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_main.h>
#include <stdbool.h>
#include <time.h>

// INPUT:
// Take file path CLI arg
// Read file and copy bytes starting at address 0x200

// PROGRAM COUNTER
// INDEX REGISTER "I": 2 bytes
// DELAY TIMER: 1 byte decremented 60/s till 0
// SOUND TIMER: 1 byte decremented 60/s till 0, beeps while not 0
// GENERAL REGISTERS: 16 * 1 byte, V0-VF

int main(int argc, char* argv[]) {
  struct ram emu_ram;
  if (!ram__create(&emu_ram)) {
    SDL_Log("Failed to init RAM.\n");
    return 1;
  }

  struct stack emu_stack;
  if (!stack__init(&emu_stack)) {
    SDL_Log("Failed to init stack.\n");
    return 1;
  }

  struct Timer timer = CreateTimer();
  struct Timer sound = CreateTimer();

  struct display disp;
  if (!display__init(&disp)) {
    SDL_Log("Failed to initialize display.\n");
    return 1;
  }

  unsigned char quit = 0;
  SDL_Event ev;
  SDL_zero(ev);

  struct timespec rem, req = {0, 16666666}; // 1/60 second

  while (quit == 0) {
    if (SDL_PollEvent(&ev) == true) {
      if (ev.type == SDL_EVENT_QUIT) {
        quit = 1;
      } else if (ev.type == SDL_EVENT_KEY_DOWN) {
        enum input key = input__from_scancode(ev.key.scancode);
        unsigned char* sprite =
            key == INPUT_NONE ? NULL : ram__find_char(emu_ram, key);
        if (sprite != NULL) {
          display__clear(disp);
          display__draw_sprite(disp, sprite, 5);
        }

        display__update(disp);
      }
    }

    nanosleep(&req, &rem);
  }

  if (!display__quit(&disp)) {
    SDL_Log("Failed to quit display!\n");
    return 1;
  }

  return 0;
}
