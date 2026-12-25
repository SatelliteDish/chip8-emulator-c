#ifndef CHIP8_H
#define CHIP8_H

#include "../counter/include/counter.h"
#include "../display/include/display.h"
#include "../input/include/input.h"
#include "../memory/include/ram.h"
#include "stack.h"
#include <stddef.h>

extern enum input current_input;

struct chip8 {
  // pointers
  uint16_t pc;  // program counter
  uint16_t idx; // index register
  size_t load_len;

  // state
  uint8_t waiting;

  // resources
  struct display display;
  struct stack stack;
  struct ram ram;
  struct counter timer;
  struct counter sound;
  uint8_t registers[16];
};

bool chip8__init(struct chip8* emu);
bool chip8__quit(struct chip8* emu);

bool chip8__load(struct chip8* emu, uint8_t* data, size_t len);
bool chip8__execute(struct chip8* emu);

bool chip8__execute_command(struct chip8* emu,
                            uint16_t cmd); // Exported for testing

#endif
