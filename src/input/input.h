#ifndef INPUT_H
#define INPUT_H

#include <stdint.h>

enum input {
  INPUT_0,
  INPUT_1,
  INPUT_2,
  INPUT_3,
  INPUT_4,
  INPUT_5,
  INPUT_6,
  INPUT_7,
  INPUT_8,
  INPUT_9,
  INPUT_A,
  INPUT_B,
  INPUT_C,
  INPUT_D,
  INPUT_E,
  INPUT_F,
  INPUT_NONE,
};

enum input input__from_scancode(uint32_t scancode);

#endif
