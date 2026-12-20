#include "input.h"

// INPUTS - Key(Mapping)
// 1(1) 2(2) 3(3) 4(C)
// Q(4) W(5) E(6) R(D)
// A(7) S(8) D(9) F(E)
// Z(A) X(0) C(B) V(F)

enum input input__from_scancode(uint32_t scancode) {
  enum input out;
  switch (scancode) {
  case 30:
    out = INPUT_1;
    break;
  case 31:
    out = INPUT_2;
    break;
  case 32:
    out = INPUT_3;
    break;
  case 33:
    out = INPUT_C;
    break;
  case 20:
    out = INPUT_4;
    break;
  case 26:
    out = INPUT_5;
    break;
  case 8:
    out = INPUT_6;
    break;
  case 21:
    out = INPUT_D;
    break;
  case 4:
    out = INPUT_7;
    break;
  case 22:
    out = INPUT_8;
    break;
  case 7:
    out = INPUT_9;
    break;
  case 9:
    out = INPUT_E;
    break;
  case 29:
    out = INPUT_A;
    break;
  case 27:
    out = INPUT_0;
    break;
  case 6:
    out = INPUT_B;
    break;
  case 25:
    out = INPUT_F;
    break;
  default:
    out = INPUT_NONE;
    break;
  }
  return out;
}
