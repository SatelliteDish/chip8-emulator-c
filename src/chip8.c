#include "chip8.h"
#include "counter/counter.h"
#include "display/display.h"
#include "input/input.h"
#include "stack.h"
#include <string.h>
#include <time.h>

#define EX_START 0x200

enum input current_input;

bool chip8__init(struct chip8* emu) {
  if (!ram__create(&emu->ram)) {
    SDL_Log("Failed to init RAM.\n");
    return false;
  }
  if (!stack__init(&emu->stack)) {
    SDL_Log("Failed to init stack.\n");
    return false;
  }
  if (!display__init(&emu->display)) {
    SDL_Log("Failed to init display.\n");
    return false;
  }
  emu->pc = EX_START; // Start execution here
  emu->load_len = 0;
  emu->timer = counter__new();
  emu->timer = counter__new();

  return true;
}

bool chip8__quit(struct chip8* emu) {
  bool success = true;
  if (!display__quit(&emu->display)) {
    SDL_Log("Failed to quit display!\n");
    success = false;
  }
  ram__free(&emu->ram);

  return success;
}

bool chip8__load(struct chip8* emu, uint8_t* data, size_t len) {
  if (len > RAM_SIZE - EX_START) { // larger than total space
    return false;
  } else if (len % 2 != 0) { // commands are 16bit so need pairs
  }
  memcpy(&emu->ram.memory[EX_START], data, sizeof(uint8_t) * len);
  emu->load_len = len;

  return false;
}

bool chip8__scan(struct chip8* emu, uint16_t* out) {
  if (emu->pc >=
      emu->load_len + EX_START - 1) { // at end of program, without overstepping
    return false;
  }
  uint16_t* pc = &emu->pc;
  uint8_t high = emu->ram.memory[*pc];
  uint8_t low = emu->ram.memory[*pc + 1];
  uint16_t val = (uint16_t)high << 8 | low;

  SDL_Log("Scanned: %X\n", val);
  *out = val;
  *pc += 2;

  return true;
}

bool chip8__execute_command(struct chip8* emu, uint16_t cmd) {
  bool success = true;

  if (cmd == 0x00E0) { // 0x00E0 Clear screen
    // clear the entire screen
    success =
        display__clear(emu->display) ? display__update(emu->display) : false;
  } else if ((cmd & 0xF000) == 0x1000) { // 0x1NNN Jump
    // set PC to NNN
    uint16_t addr = cmd & 0x0FFF;
    emu->pc = addr;
  } else if ((cmd & 0xF000) == 0x6000) { // 0x6XNN Set
    // set register VX to NN
    uint8_t vx = (cmd & 0x0F00) >> 8;
    uint8_t val = cmd & 0x00FF;
    emu->registers[vx] = val;
  } else if ((cmd & 0xF000) == 0x7000) { // 0x7XNN Add
    // add value NN to register VX
    uint8_t vx = (cmd & 0x0F00) >> 8;
    uint8_t val = cmd & 0x00FF;
    emu->registers[vx] += val;
  } else if ((cmd & 0xF000) == 0xA000) { // 0xANNN Set IDX
    // set index register to NNN
    emu->idx = cmd & 0x0FFF;
  } else if ((cmd & 0xF000) == 0xD000) { // 0xDXYN Draw
    // draw a sprite N pixels tall from location idx points to
    // at x position held at VX, and y held at VY
    uint8_t x = emu->registers[(cmd & 0X0F00) >> 8];
    uint8_t y = emu->registers[(cmd & 0X00F0) >> 4];
    uint8_t* sprite = &emu->ram.memory[emu->idx];
    uint8_t sprite_len = cmd & 0x000F;

    display__draw_sprite(emu->display, x, y, sprite, sprite_len);
  } else if ((cmd & 0xF000) == 0x2000) { // 0x2NNN Call Subroutine
    // move to NNN and push return location
    uint16_t addr = cmd & 0x0FFF;
    stack__push(&emu->stack, emu->pc); // push return location
    emu->pc = addr;
  } else if (cmd == 0x00EE) { // 0x00EE Return
    uint16_t popped;
    stack__pop(&emu->stack, &popped);
    emu->pc = popped;
  } else if ((cmd & 0xF000) == 0x3000) { // 0x3XNN Skip conditionally
    // skips next instruction if VX == NN
    uint8_t x = (cmd & 0x0F00) >> 8;
    uint8_t nn = cmd & 0x00FF;

    if (emu->registers[x] == nn) {
      emu->pc += 2;
    }
  } else if ((cmd & 0xF000) == 0x4000) { // 0x4XNN Skip conditionally
    // skips next instruction if VX != NN
    uint8_t x = (cmd & 0x0F00) >> 8;
    uint8_t nn = cmd & 0x00FF;

    if (emu->registers[x] != nn) {
      emu->pc += 2;
    }
  } else if ((cmd & 0xF000) == 0x5000) { // 0x5XY0 Skip conditionally
    // skips next instruction if VX == VY
    uint8_t x = (cmd & 0x0F00) >> 8;
    uint8_t y = (cmd & 0x00F0) >> 4;

    if (emu->registers[x] == emu->registers[y]) {
      emu->pc += 2;
    }
  } else if ((cmd & 0xF000) == 0x9000) { // 0x9XY0 Skip conditionally
    // skips next instruction if VX != VY
    uint8_t x = (cmd & 0x0F00) >> 8;
    uint8_t y = (cmd & 0x00F0) >> 4;

    if (emu->registers[x] != emu->registers[y]) {
      emu->pc += 2;
    }
  } else {
    success = false;
  }

  return success;
}

bool chip8__execute(struct chip8* emu) {
  uint16_t cmd;
  bool success = true;

  struct timespec rem, req = {0, 1428571}; // 1/700 second
  while (chip8__scan(emu, &cmd)) {
    current_input = poll_event();
    if (current_input == INPUT_EXIT) {
      SDL_Log("Received exit\n");
      break;
    }
    if (!chip8__execute_command(emu, cmd)) {
      success = false;
      break;
    }
    display__update(emu->display);
    nanosleep(&req, &rem);
  }

  return success;
}
