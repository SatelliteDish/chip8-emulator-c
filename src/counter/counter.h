#ifndef TIMER_H
#define TIMER_H

#include <stdbool.h>
#include <stdint.h>

struct counter {
  uint8_t remaining;
};

struct counter counter__new();

bool counter__set(struct counter* c, uint8_t dur);
bool counter__decrement(struct counter* c);
bool counter__is_running(struct counter* c);

#endif
