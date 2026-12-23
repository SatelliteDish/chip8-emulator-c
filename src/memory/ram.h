#ifndef RAM_H
#define RAM_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define RAM_SIZE 4096 // 4KB
#define RAM_FREE 4096 - 0x200

#define FONT_OFFSET 0x050

struct ram {
  uint8_t* memory;
  size_t size;
};

bool ram__create(struct ram* memory);
void ram__free(struct ram* memory);

uint8_t* ram__find_char(struct ram r, unsigned char c);

#endif
