# Chip8 Emulator
Chip8 is an interpreted language first used in the COSMACK VIP in 1977. This is a simple emulator for an 8-bit microprocessor running a Chip8 interpreter. It's written entirely in C, and the only library used in the main binary is SDL3 for the graphics, and CUnit is used for testing but left out of the main binary.

This is just built for fun and learning, and is not complete. It can currently run some basic programs such as the IBM logo included in the example, but not all features have been implemented.

**Warning**: This is making basic features such as responding to close signals. Currently the process will read as hanging even while running correctly. This will be fixed in the near future
