#include "include/input.h"
#include <SDL3/SDL.h>

// INPUTS - Key(Mapping)
// 1(1) 2(2) 3(3) 4(C)
// Q(4) W(5) E(6) R(D)
// A(7) S(8) D(9) F(E)
// Z(A) X(0) C(B) V(F)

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
