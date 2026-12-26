#include "include/chip8.h"
#include "counter/include/counter.h"
#include "display/include/display.h"
#include "include/stack.h"
#include "input/include/input.h"
#include "memory/include/ram.h"
#include <stdio.h>
#include <stdlib.h>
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
  emu->waiting = 0x00;
  SDL_zero(current_input);

  for (int i = 0; i < 16; i++) { // Zero registers
    emu->registers[i] = 0;
  }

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
    success = display__clear(&emu->display);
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
  } else if ((cmd & 0xF000) == 0xB000) { // 0xBNNN Set IDX w/ offset
    // set index register to NNN + V0
    emu->idx = (cmd & 0x0FFF) + emu->registers[0x0];
  } else if ((cmd & 0xF000) == 0xC000) { // 0xCXNN Random
    // Generates a random number, ANDs it with NN, stores result in VX
    uint8_t x = (cmd & 0x0F00) >> 8;
    uint8_t nn = cmd & 0x00FF;
    uint8_t rnd = rand();
    emu->registers[x] = rnd & nn;
  } else if ((cmd & 0xF000) == 0xD000) { // 0xDXYN Draw
    // draw a sprite N pixels tall from location idx points to
    // at x position held at VX, and y held at VY
    uint8_t x = emu->registers[(cmd & 0X0F00) >> 8];
    uint8_t y = emu->registers[(cmd & 0X00F0) >> 4];
    uint8_t* sprite = &emu->ram.memory[emu->idx];
    uint8_t sprite_len = cmd & 0x000F;

    if (display__draw_sprite(&emu->display, x, y, sprite, sprite_len)) {
      emu->registers[0xF] = 1;
    } else {
      emu->registers[0xF] = 0;
    }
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
  } else if ((cmd & 0xF00F) == 0x5000) { // 0x5XY0 Skip conditionally
    // skips next instruction if VX == VY
    uint8_t x = (cmd & 0x0F00) >> 8;
    uint8_t y = (cmd & 0x00F0) >> 4;

    if (emu->registers[x] == emu->registers[y]) {
      emu->pc += 2;
    }
  } else if ((cmd & 0xF00F) == 0x9000) { // 0x9XY0 Skip conditionally
    // skips next instruction if VX != VY
    uint8_t x = (cmd & 0x0F00) >> 8;
    uint8_t y = (cmd & 0x00F0) >> 4;

    if (emu->registers[x] != emu->registers[y]) {
      emu->pc += 2;
    }
  } else if ((cmd & 0xF0FF) == 0xE09E) { // 0xEX9E Skip if key
    // skips one instruction if key VX is currently pressed
    uint8_t x = (cmd & 0x0F00) >> 8;
    if (key_is_pressed(emu->registers[x])) {
      emu->pc += 2;
    }
  } else if ((cmd & 0xF0FF) == 0xE0A1) { // 0xEXA1 Skip if not key
    // skips one instruction if key X is not currently pressed
    uint8_t x = (cmd & 0x0F00) >> 8;
    if (!key_is_pressed(emu->registers[x])) {
      emu->pc += 2;
    }
  } else if ((cmd & 0xF00F) == 0x8000) { // 0x8XY0 Set
    // VX is set to VY
    uint8_t x = (cmd & 0x0F00) >> 8;
    uint8_t y = (cmd & 0x00F0) >> 4;
    emu->registers[x] = emu->registers[y];
  } else if ((cmd & 0xF00F) == 0x8001) { // 0x8XY1 Binary OR
    // VX is set to VX | VY
    uint8_t x = (cmd & 0x0F00) >> 8;
    uint8_t y = (cmd & 0x00F0) >> 4;
    emu->registers[x] = emu->registers[x] | emu->registers[y];
  } else if ((cmd & 0xF00F) == 0x8002) { // 0x8XY2 Binary AND
    // VX is set to VX & VY
    uint8_t x = (cmd & 0x0F00) >> 8;
    uint8_t y = (cmd & 0x00F0) >> 4;
    emu->registers[x] = emu->registers[x] & emu->registers[y];
  } else if ((cmd & 0xF00F) == 0x8003) { // 0x8XY3 Logical XOR
    // VX is set to VX ^ VY
    uint8_t x = (cmd & 0x0F00) >> 8;
    uint8_t y = (cmd & 0x00F0) >> 4;
    emu->registers[x] = emu->registers[x] ^ emu->registers[y];
  } else if ((cmd & 0xF00F) == 0x8004) { // 0x8XY4 Add
    // VX is set to VX + VY
    uint8_t x = (cmd & 0x0F00) >> 8;
    uint8_t y = (cmd & 0x00F0) >> 4;
    emu->registers[x] = emu->registers[x] + emu->registers[y];
  } else if ((cmd & 0xF00F) == 0x8005) { // 0x8XY5 Subtract
    // VX is set to VX - VY
    uint8_t x = (cmd & 0x0F00) >> 8;
    uint8_t y = (cmd & 0x00F0) >> 4;
    emu->registers[0xF] =
        emu->registers[x] >= emu->registers[y] ? 1 : 0; // set carry register
    emu->registers[x] = emu->registers[x] - emu->registers[y];
  } else if ((cmd & 0xF00F) == 0x8007) { // 0x8XY7 Subtract
    // VX is set to VY - VX
    uint8_t x = (cmd & 0x0F00) >> 8;
    uint8_t y = (cmd & 0x00F0) >> 4;
    emu->registers[0xF] =
        emu->registers[y] >= emu->registers[x] ? 1 : 0; // set carry register
    emu->registers[x] = emu->registers[y] - emu->registers[x];
  } else if ((cmd & 0xF00F) == 0x8006) { // 0x8XY6 Right Shift
    // set VX to VY, then shift 1 right
    uint8_t x = (cmd & 0x0F00) >> 8;
    uint8_t y = (cmd & 0x00F0) >> 4;
    uint8_t* vx = &emu->registers[x];
    *vx = emu->registers[y];
    uint8_t lost = *vx & 0x01; // get first bit
    *vx = *vx >> 1;
    emu->registers[0xF] = lost;
  } else if ((cmd & 0xF00F) == 0x800E) { // 0x8XYE Left Shift
    // set VX to VY, then shift 1 Left
    uint8_t x = (cmd & 0x0F00) >> 8;
    uint8_t y = (cmd & 0x00F0) >> 4;
    uint8_t* vx = &emu->registers[x];
    *vx = emu->registers[y];
    uint8_t lost = (*vx & 0x80) >> 7; // get last bit and shift to place
    *vx = *vx << 1;
    emu->registers[0xF] = lost;
  } else if ((cmd & 0xF0FF) == 0xF007) { // 0xFX07 Read timer
    // Sets VX to current value of timer
    uint8_t x = (cmd & 0x0F00) >> 8;
    emu->registers[x] = emu->timer.remaining;
  } else if ((cmd & 0xF0FF) == 0xF015) { // 0xFX15 Set timer
    // Sets timer to VX
    uint8_t x = (cmd & 0x0F00) >> 8;
    emu->timer.remaining = emu->registers[x];
  } else if ((cmd & 0xF0FF) == 0xF018) { // 0xFX18 Set sound
    // Sets sound timer to VX
    uint8_t x = (cmd & 0x0F00) >> 8;
    emu->sound.remaining = emu->registers[x];
  } else if ((cmd & 0xF0FF) == 0xF01E) { // 0xFX1E Add to index
    // Add VX to idx
    uint8_t x = (cmd & 0x0F00) >> 8;
    emu->idx += emu->registers[x];
  } else if ((cmd & 0xF0FF) == 0xF00A) { // 0xFX0A Wait for key
    uint8_t x = (cmd & 0x0F00) >> 8;
    // blocks until key is pressed
    emu->waiting = 0x10 & x;
    // TODO: This needs lots of fixing. PC should maybe be decremented here? Not
    // sure what that would do but the docs seems to specify it. Timer also need
    // to keep running, which I think means this needs to be handled entirely
    // differently. Probably something like a global wait bool that skips
    // instructions but not timers
  } else if ((cmd & 0xF0FF) == 0xF029) { // 0xFX29 Font character
    // idx is set to the address of the hexidecimal char in VX
    uint8_t x = (cmd & 0x0F00) >> 8;
    emu->idx = FONT_OFFSET + ((emu->registers[x] & 0x0F) * 5);
  } else if ((cmd & 0xF0FF) == 0xF033) { // 0xFX33 Decimal conversion
    // stores decimal digits for the number VX in memory starting at idx
    // always stores 3 digits
    uint8_t x = (cmd & 0x0F00) >> 8;
    uint8_t num = emu->registers[x];
    uint16_t start = emu->idx;
    emu->ram.memory[start + 2] = num % 10;
    emu->ram.memory[start + 1] = num / 10 % 10;
    emu->ram.memory[start] = num / 100 % 10;
  } else if ((cmd & 0xF0FF) == 0xF055) { // 0xFX55 Store in memory
    // each register 0-X inclusive is stored in successive memory values
    // starting with idx
    uint8_t x = (cmd & 0x0F00) >> 8;
    uint8_t* start = &emu->ram.memory[emu->idx];
    for (int i = 0; i <= x; i++) {
      start[i] = emu->registers[i];
    }
  } else if ((cmd & 0xF0FF) == 0xF065) { // 0xFX65 Load from memory
    // values idx -> (idx + x - 1) are assigned to V0 -> VX
    uint8_t x = (cmd & 0x0F00) >> 8;
    uint8_t* start = &emu->ram.memory[emu->idx];
    for (int i = 0; i <= x; i++) {
      emu->registers[i] = start[i];
    }
  } else {
    success = false;
  }

  return success;
}

bool chip8__execute(struct chip8* emu) {
  uint16_t cmd;
  bool success = true;
  bool running = true;

  struct timespec rem, req = {0, 1428571}; // 1/700 second
  long timer = 0;
  while (running) {
    current_input = poll_event();
    if (current_input == INPUT_EXIT) {
      SDL_Log("Received exit\n");
      break;
    }
    if ((emu->waiting & 0xF0) == 0x10 && !key_is_pressed(emu->waiting & 0x0F)) {
      break;
    }

    if (!chip8__scan(emu, &cmd)) {
      break;
    }
    if (!chip8__execute_command(emu, cmd)) {
      success = false;
      break;
    }
    if (timer / 16666666 > 0) {
      timer -= 16666666;
      display__update(&emu->display);
      counter__decrement(&emu->timer);
      counter__decrement(&emu->sound);
    }
    nanosleep(&req, &rem);
    timer += 1428571;
  }

  return success;
}
