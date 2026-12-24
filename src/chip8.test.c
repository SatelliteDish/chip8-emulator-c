#include "include/chip8.test.h"
#include "include/chip8.h"
#include <CUnit/CUnit.h>
#include <CUnit/TestDB.h>
#include <stddef.h>
#include <stdint.h>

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

static int init_suite() { return 0; }

static int clean_suite() { return 0; }

bool add_chip8_suite() {
  CU_pSuite suite = CU_add_suite("timer", init_suite, clean_suite);
  if (!suite) {
    return false;
  }

  return CU_ADD_TEST(suite, loaded_data_is_present);
}
