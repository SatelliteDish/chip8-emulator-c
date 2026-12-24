#include "include/stack.h"

// STACK: N * 2 bytes
// Typical size is 16 frames min

bool stack__init(struct stack* s) {
  *s = (struct stack){
      .size = STACK_SIZE,
      .position = 0,
      .memory = {0},
  };

  return true;
}

/**
 * @brief pops the last item off the stack, returns false if stack is empty
 */
bool stack__pop(struct stack* s, uint16_t* out) {
  if (s->position == 0) { // If nothing to pop, fail
    return false;
  }

  // Get pointer to last
  uint16_t* last = &s->memory[s->position - 1];
  *out = *last;  // move last val out
  *last = 0;     // zero last
  s->position--; // decrement position

  return true;
}

bool stack__push(struct stack* s, uint16_t ins) {
  if (s->position == s->size) { // Stack is full
    return false;
  }

  // Add at last position
  s->memory[s->position] = ins;
  s->position++; // increment position

  return true;
}

bool stack__peek(struct stack* s, uint16_t* out) {
  if (s->position == 0) {
    return false;
  }

  *out = s->memory[s->position - 1];
  return true;
}
