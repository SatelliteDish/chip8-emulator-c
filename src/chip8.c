#include "display.h"
#include "timer/timer.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdbool.h>
#include <stdio.h>
#include <time.h>

// MEMORY: 4KB 4096 bytes
// All memory is writeable
// Execution starts at adress 200
// 000-1FF was used for intepreter, can be left blank

// FONT: 0-F 4px wide 5px tall
// Put it in the beginning of RAM, convention is 050-09F

// INPUT:
// Take file path CLI arg
// Read file and copy bytes starting at address 0x200

// PROGRAM COUNTER
// INDEX REGISTER "I": 2 bytes
// STACK: N * 2 bytes
// DELAY TIMER: 1 byte decremented 60/s till 0
// SOUND TIMER: 1 byte decremented 60/s till 0, beeps while not 0
// GENERAL REGISTERS: 16 * 1 byte, V0-VF

// INPUTS - Key(Mapping)
// 1(1) 2(2) 3(3) 4(C)
// Q(4) W(5) E(6) R(D)
// A(7) S(8) D(9) F(E)
// Z(A) X(0) C(B) V(F)

bool write_font_to_memory(unsigned char *mem);
void print_char(unsigned char *mem, int idx);

int main(int argc, char *argv[]) {
  SDL_Window *window = NULL;
  SDL_Surface *surface = NULL;

  unsigned char memory[4096] = {0};
  if (!write_font_to_memory(memory)) {
    SDL_Log("Failed to load font into memory.\n");
    return 1;
  }

  short int stack[16] = {0};
  struct Timer timer = CreateTimer();
  struct Timer sound = CreateTimer();

  if (!Display_Init(&window, &surface)) {
    SDL_Log("Failed to initialize display.\n");
    return 1;
  }

  unsigned char quit = 0;
  SDL_Event ev;
  SDL_zero(ev);

  struct timespec rem, req = {0, 16666666}; // 1/60 second
  Display_SetPixel(surface, 0, 0);
  Display_SetPixel(surface, 32, 16);
  Display_Update(window);

  while (quit == 0) {
    if (SDL_PollEvent(&ev) == true) {
      if (ev.type == SDL_EVENT_QUIT) {
        quit = 1;
      }
    }

    nanosleep(&req, &rem);
  }

  if (!Display_Quit(&window, &surface)) {
    SDL_Log("Failed to quit display!\n");
    return 1;
  }

  return 0;
}

bool write_font_to_memory(unsigned char *mem) {
  unsigned char font[] = {
      0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
      0x20, 0x60, 0x20, 0x20, 0x70, // 1
      0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
      0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
      0x90, 0x90, 0xF0, 0x10, 0x10, // 4
      0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
      0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
      0xF0, 0x10, 0x20, 0x40, 0x40, // 7
      0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
      0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
      0xF0, 0x90, 0xF0, 0x90, 0x90, // A
      0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
      0xF0, 0x80, 0x80, 0x80, 0xF0, // C
      0xE0, 0x90, 0x90, 0x90, 0xE0, // D
      0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
      0xF0, 0x80, 0xF0, 0x80, 0x80  // F
  };
  int font_size = sizeof(font) / sizeof(font[0]); // Should be 80, 80/1

  for (int i = 0; i < font_size; i++) {
    int mem_idx = 80 + i; // Offset to start writing font at 0x050
    mem[mem_idx] = font[i];
  }

  return true;
}

void print_char(unsigned char *mem, int idx) {
  int offset = 0x50;
  int char_len = 5;

  for (int i = 0; i < char_len; i++) {
    printf("%02b\n", mem[offset + idx + i]);
  }
}
