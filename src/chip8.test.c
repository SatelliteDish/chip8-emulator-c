#include "include/chip8.test.h"
#include "include/chip8.h"
#include <CUnit/CUnit.h>
#include <CUnit/TestDB.h>
#include <complex.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

static struct chip8 get_chip8() {
  struct chip8 out;
  CU_ASSERT_TRUE(chip8__init(&out));

  return out;
}

static void loaded_data_is_present() {
  struct chip8 emu = get_chip8();
  uint8_t data[] = {
      123, 66, 34, 42, 56, 12, 57, 85, 111, 154, 232, 243, 5, 8,
  };
  size_t data_len = sizeof(data) / sizeof(data[0]);

  chip8__load(&emu, data, data_len);
  for (int i = 0; i < data_len; i++) {
    CU_ASSERT_EQUAL(data[i], emu.ram.memory[emu.pc + i]);
  }
}

/********************************************
 *                0x1NNN
 *******************************************/
static void jump_moves_pc() {
  struct chip8 emu = get_chip8();

  // Jump to number, ensure PC == number
  uint16_t r = rand() & 0x0FFF; // Drop first nibble
  uint16_t cmd = r | 0x1000;    // Make first nibble 0x1
  chip8__execute_command(&emu, cmd);

  CU_ASSERT_EQUAL(emu.pc, r);
}

/********************************************
 *                0x6XNN
 *******************************************/
static void set_puts_expected_val_in_register() {
  struct chip8 emu = get_chip8();

  uint8_t reg = rand() & 0x0F; // Drop first nibble
  uint8_t val = rand();
  // Construct command, 0x6(reg)(val)
  uint16_t cmd = 0x6000 | ((uint16_t)reg << 8) | val;

  chip8__execute_command(&emu, cmd);
  CU_ASSERT_EQUAL(emu.registers[reg], val);
}

/********************************************
 *                0x7XNN
 *******************************************/
static void add_sums_to_expected() {
  struct chip8 emu = get_chip8();
  uint8_t reg = rand() & 0x0F; // Drop first nibble
  uint8_t orig = rand();
  uint8_t val = rand();

  // Set base value
  emu.registers[reg] = orig;

  // Construct command, 0x7(reg)(val)
  uint16_t cmd = 0x7000 | ((uint16_t)reg << 8) | val;

  chip8__execute_command(&emu, cmd);
  // Cast to expect overflow
  CU_ASSERT_EQUAL(emu.registers[reg], (uint8_t)(orig + val));
}

/********************************************
 *                0xANNN
 *******************************************/
static void set_idx_changes_idx_to_expected() {
  struct chip8 emu = get_chip8();

  // Set idx to number, ensure idx == number
  uint16_t r = rand() & 0x0FFF; // Drop first nibble
  uint16_t cmd = r | 0xA000;    // Make first nibble 0xA
  chip8__execute_command(&emu, cmd);

  CU_ASSERT_EQUAL(emu.idx, r);
}

/********************************************
 *                0xBNNN
 *******************************************/
static void set_with_offset_changes_idx_to_expected() {
  struct chip8 emu = get_chip8();

  // Set V0 to a random number
  // Set idx with offset, ensure idx == number + offset
  uint8_t offset = rand();
  uint16_t set = rand() & 0x0FFF; // Drop first nibble
  uint16_t cmd = set | 0xB000;    // Make first nibble 0xA
  emu.registers[0] = offset;

  chip8__execute_command(&emu, cmd);
  CU_ASSERT_EQUAL(emu.idx, set + offset);
}

/********************************************
 *                0xCXNN
 *******************************************/
static void random_values_as_expected() {
  struct chip8 emu = get_chip8();

  uint8_t reg = rand() & 0x0F;
  uint8_t nn = rand();

  uint16_t all_zero_cmd = 0xC000 & (reg << 8) & nn;
  chip8__execute_command(&emu, all_zero_cmd);
  CU_ASSERT_EQUAL(emu.registers[reg], 0x0000);
}

/********************************************
 *                0xFX33
 *******************************************/
static void decimal_conversion_works_as_expected() {
  struct chip8 emu = get_chip8();

  uint8_t reg = rand() & 0x0F;
  uint16_t cmd = 0xF033 | (reg << 8);

  emu.registers[reg] = 123;
  chip8__execute_command(&emu, cmd);

  CU_ASSERT_EQUAL(emu.ram.memory[emu.idx], 1);
  CU_ASSERT_EQUAL(emu.ram.memory[emu.idx + 1], 2);
  CU_ASSERT_EQUAL(emu.ram.memory[emu.idx + 2], 3);

  emu.registers[reg] = 5;
  chip8__execute_command(&emu, cmd);

  CU_ASSERT_EQUAL(emu.ram.memory[emu.idx], 0);
  CU_ASSERT_EQUAL(emu.ram.memory[emu.idx + 1], 0);
  CU_ASSERT_EQUAL(emu.ram.memory[emu.idx + 2], 5);

  emu.registers[reg] = 255;
  chip8__execute_command(&emu, cmd);

  CU_ASSERT_EQUAL(emu.ram.memory[emu.idx], 2);
  CU_ASSERT_EQUAL(emu.ram.memory[emu.idx + 1], 5);
  CU_ASSERT_EQUAL(emu.ram.memory[emu.idx + 2], 5);
}

/********************************************
 *                0xEX93
 *******************************************/
static void skips_if_key_pressed() {
  struct chip8 emu = get_chip8();
  uint16_t start = emu.pc;

  current_input = INPUT_NONE;
  chip8__execute_command(&emu, 0xE39E);
  CU_ASSERT_EQUAL(emu.pc, start);

  current_input = INPUT_5;
  chip8__execute_command(&emu, 0xE39E);
  CU_ASSERT_EQUAL(emu.pc, start);

  chip8__execute_command(&emu, 0xE59E);
  CU_ASSERT_EQUAL(emu.pc, start + 2);
}

/********************************************
 *                Setup
 *******************************************/
static int init_suite() { return 0; }

static int clean_suite() { return 0; }

bool add_chip8_suite() {
  CU_pSuite suite = CU_add_suite("chip8", init_suite, clean_suite);
  if (!suite) {
    return false;
  }

  return CU_ADD_TEST(suite, loaded_data_is_present) &&
         CU_ADD_TEST(suite, jump_moves_pc) &&
         CU_ADD_TEST(suite, set_puts_expected_val_in_register) &&
         CU_ADD_TEST(suite, add_sums_to_expected) &&
         CU_ADD_TEST(suite, set_idx_changes_idx_to_expected) &&
         CU_ADD_TEST(suite, set_with_offset_changes_idx_to_expected) &&
         CU_ADD_TEST(suite, random_values_as_expected) &&
         CU_ADD_TEST(suite, decimal_conversion_works_as_expected) &&
         CU_ADD_TEST(suite, skips_if_key_pressed);
}
