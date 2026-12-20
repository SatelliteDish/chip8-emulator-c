#include "display.h"
#include "timer/timer.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_main.h>
#include <stdbool.h>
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

bool write_font_to_memory(unsigned char* mem);
void print_char(unsigned char* mem, int idx);
unsigned char* get_char_sprite(unsigned char* memory, unsigned char character);

int main(int argc, char* argv[]) {
  SDL_Window* window = NULL;
  SDL_Surface* surface = NULL;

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

  while (quit == 0) {
    if (SDL_PollEvent(&ev) == true) {
      if (ev.type == SDL_EVENT_QUIT) {
        quit = 1;
      } else if (ev.type == SDL_EVENT_KEY_DOWN) {
        unsigned char* sprite;
        switch (ev.key.scancode) {
        case 30:
          sprite = get_char_sprite(memory, 0x1);
          break;
        case 31:
          sprite = get_char_sprite(memory, 0x2);
          break;
        case 32:
          sprite = get_char_sprite(memory, 0x3);
          break;
        case 33:
          sprite = get_char_sprite(memory, 0xC);
          break;
        case 20:
          sprite = get_char_sprite(memory, 0x4);
          break;
        case 26:
          sprite = get_char_sprite(memory, 0x5);
          break;
        case 8:
          sprite = get_char_sprite(memory, 0x6);
          break;
        case 21:
          sprite = get_char_sprite(memory, 0xD);
          break;
        case 4:
          sprite = get_char_sprite(memory, 0x7);
          break;
        case 22:
          sprite = get_char_sprite(memory, 0x8);
          break;
        case 7:
          sprite = get_char_sprite(memory, 0x9);
          break;
        case 9:
          sprite = get_char_sprite(memory, 0xE);
          break;
        case 29:
          sprite = get_char_sprite(memory, 0xA);
          break;
        case 27:
          sprite = get_char_sprite(memory, 0x0);
          break;
        case 6:
          sprite = get_char_sprite(memory, 0xB);
          break;
        case 25:
          sprite = get_char_sprite(memory, 0xF);
          break;
        default:
          sprite = NULL;
          break;
        }
        if (sprite != NULL) {
          Display_DrawSprite(surface, sprite, 5);
        }

        Display_Update(window);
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

bool write_font_to_memory(unsigned char* mem) {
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
    int mem_idx = 0x050 + i; // Offset to start writing font at 0x050
    mem[mem_idx] = font[i];
  }

  return true;
}

unsigned char* get_char_sprite(unsigned char* memory, unsigned char character) {
  return &memory[80 + (character * 5)];
}
