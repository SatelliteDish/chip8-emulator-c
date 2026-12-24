#include "./include/counter.h"

struct counter counter__new() { return (struct counter){.remaining = 0}; }

bool counter__set(struct counter* c, uint8_t dur) {
  c->remaining = dur;

  return true;
}

bool counter__decrement(struct counter* c) {
  if (c->remaining == 0) {
    return false;
  }

  c->remaining--;
  return true;
}

bool counter__is_running(struct counter* c) { return c->remaining > 0; }
