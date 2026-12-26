#include "include/input.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_keyboard.h>

// INPUTS - Key(Mapping)
// 1(1) 2(2) 3(3) 4(C)
// Q(4) W(5) E(6) R(D)
// A(7) S(8) D(9) F(E)
// Z(A) X(0) C(B) V(F)

bool input_to_scancode(uint8_t input, enum SDL_Scancode* out);

enum input input__from_scancode(uint32_t scancode) {
  enum input out;
  switch (scancode) {
  case SDL_SCANCODE_1:
    out = INPUT_1;
    break;
  case SDL_SCANCODE_2:
    out = INPUT_2;
    break;
  case SDL_SCANCODE_3:
    out = INPUT_3;
    break;
  case SDL_SCANCODE_4:
    out = INPUT_C;
    break;
  case SDL_SCANCODE_Q:
    out = INPUT_4;
    break;
  case SDL_SCANCODE_W:
    out = INPUT_5;
    break;
  case SDL_SCANCODE_E:
    out = INPUT_6;
    break;
  case SDL_SCANCODE_R:
    out = INPUT_D;
    break;
  case SDL_SCANCODE_A:
    out = INPUT_7;
    break;
  case SDL_SCANCODE_S:
    out = INPUT_8;
    break;
  case SDL_SCANCODE_D:
    out = INPUT_9;
    break;
  case SDL_SCANCODE_F:
    out = INPUT_E;
    break;
  case SDL_SCANCODE_Z:
    out = INPUT_A;
    break;
  case SDL_SCANCODE_X:
    out = INPUT_0;
    break;
  case SDL_SCANCODE_C:
    out = INPUT_B;
    break;
  case SDL_SCANCODE_V:
    out = INPUT_F;
    break;
  case SDL_SCANCODE_ESCAPE:
    out = INPUT_EXIT;
    break;
  default:
    out = INPUT_NONE;
    break;
  }
  return out;
}

bool input_to_scancode(uint8_t input, enum SDL_Scancode* out) {
  switch (input) {
  case 0x00:
    *out = SDL_SCANCODE_X;
    break;
  case 0x01:
    *out = SDL_SCANCODE_1;
    break;
  case 0x02:
    *out = SDL_SCANCODE_2;
    break;
  case 0x03:
    *out = SDL_SCANCODE_3;
    break;
  case 0x04:
    *out = SDL_SCANCODE_Q;
    break;
  case 0x05:
    *out = SDL_SCANCODE_W;
    break;
  case 0x06:
    *out = SDL_SCANCODE_E;
    break;
  case 0x07:
    *out = SDL_SCANCODE_A;
    break;
  case 0x08:
    *out = SDL_SCANCODE_S;
    break;
  case 0x09:
    *out = SDL_SCANCODE_D;
    break;
  case 0x0A:
    *out = SDL_SCANCODE_Z;
    break;
  case 0x0B:
    *out = SDL_SCANCODE_C;
    break;
  case 0x0C:
    *out = SDL_SCANCODE_4;
    break;
  case 0x0D:
    *out = SDL_SCANCODE_R;
    break;
  case 0x0E:
    *out = SDL_SCANCODE_F;
    break;
  case 0x0F:
    *out = SDL_SCANCODE_V;
    break;
  default:
    return false;
  }
  return true;
}

enum input poll_event() {
  SDL_Event ev;
  if (!SDL_PollEvent(&ev)) { // no event
    return INPUT_NONE;
  }

  if (ev.type == SDL_EVENT_QUIT) {
    return INPUT_EXIT;
  } else if (ev.type == SDL_EVENT_KEY_DOWN) {
    return input__from_scancode(ev.key.scancode);
  } else {
    return INPUT_NONE;
  }
}

bool key_is_pressed(uint8_t key) {
  int key_num;
  const bool* key_states = SDL_GetKeyboardState(&key_num);

  enum SDL_Scancode code;
  if (!input_to_scancode(key, &code)) {
    return false;
  }
  if (code < key_num) {
    return key_states[code];
  }

  return false;
}
