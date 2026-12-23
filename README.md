# Chip8 Emulator

Chip8 is an interpreted language first used in the COSMACK VIP in 1977. This is a simple emulator for an 8-bit microprocessor running a Chip8 interpreter. It's written entirely in C, and the only library used in the main binary is SDL3 for the graphics, and CUnit is used for testing but left out of the main binary.

This is just built for fun and learning, and is not complete. It can currently run some basic programs such as the IBM logo included in the example, but not all features have been implemented.

## Input

Chip8 allows for 16 characters to be input, one for each hexadecimal character. The only additional input handled by the emulator is the escape key, which immediately quits execution. Other than that, this uses the typical control scheme based on the COSMACK VIP layout.

```txt
1(1) | 2(2) | 3(3) | 4(C)
Q(4) | W(5) | E(6) | R(D)
A(7) | S(8) | D(9) | F(E)
Z(A) | X(0) | C(B) | V(F)
```

> *Real key(emulated key)*
