#ifndef STACK_H
#define STACK_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Current stack size, can be upped
#define STACK_SIZE 16

struct stack {
  size_t size;
  size_t position;
  uint16_t memory[STACK_SIZE];
};

bool stack__init(struct stack* s);

bool stack__pop(struct stack* s, uint16_t* out);
bool stack__push(struct stack* s, uint16_t ins);
bool stack__peek(struct stack* s, uint16_t* out);

#endif
