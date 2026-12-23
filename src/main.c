#include "chip8.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_main.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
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
  if (argc != 2) {
    SDL_Log("Usage: %s <BIN_PATH>\n", argv[0]);
    return 1;
  }

  srand(time(NULL)); // Seed random
  struct chip8 emu;
  if (!chip8__init(&emu)) {
    SDL_Log("Failed to init emulator!\n");
    return 1;
  }

  FILE* fptr = fopen(argv[1], "r");
  fseek(fptr, 0, SEEK_END);
  size_t f_len = ftell(fptr);
  f_len = f_len > RAM_FREE ? RAM_FREE : f_len;
  rewind(fptr);

  uint8_t f_buf[RAM_FREE];
  fread(f_buf, 1, f_len, fptr);
  fclose(fptr);

  chip8__load(&emu, f_buf, f_len);

  unsigned char quit = 0;
  SDL_Event ev;
  SDL_zero(ev);

  // struct timespec rem, req = {0, 16666666}; // 1/60 second
  //
  // while (quit == 0) {
  //   if (SDL_PollEvent(&ev) == true) {
  //     if (ev.type == SDL_EVENT_QUIT) {
  //       quit = 1;
  //     } else if (ev.type == SDL_EVENT_KEY_DOWN) {
  //       enum input key = input__from_scancode(ev.key.scancode);
  //       unsigned char* sprite =
  //           key == INPUT_NONE ? NULL : ram__find_char(emu.ram, key);
  //       if (sprite != NULL) {
  //         display__clear(emu.display);
  //         display__draw_sprite(emu.display, 32, 16, sprite, 5);
  //       }
  //
  //       display__update(emu.display);
  //     }
  //   }
  //
  //   nanosleep(&req, &rem);
  // }

  chip8__execute(&emu);

  if (!chip8__quit(&emu)) {
    SDL_Log("Failed to quit emulator!\n");
    return 1;
  }

  return 0;
}
