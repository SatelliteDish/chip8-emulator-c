#include "ram.h"
#include "font.h"
#include <stdlib.h>

// RAM: 4KB 4096 bytes
// All memory is writeable
// Execution starts at adress 200
// 000-1FF was used for intepreter, can be left blank
// I'm storing the font there as is typical

#define RAM_SIZE 4096 // 4KB
#define FONT_OFFSET 0x050

// Create and initialize a new RAM struct of expected size
bool ram__create(struct ram* ptr) {
  uint8_t* memory = malloc(sizeof(uint8_t) * RAM_SIZE);
  if (memory == NULL) {
    return false;
  }

  // Insert font starting at the offset
  load_font(&memory[FONT_OFFSET]);

  // Set values
  ptr->memory = memory;
  ptr->size = RAM_SIZE;

  return true;
}

// Free the memory backing RAM
void ram__free(struct ram* r_pt) { free(r_pt->memory); }

uint8_t* ram__find_char(struct ram r, unsigned char c) {
  return &r.memory[FONT_OFFSET + (c * 5)]; // each is 5 bytes long
}
