#include "counter/include/counter.test.h"
#include "include/chip8.test.h"
#include "include/stack.test.h"
#include <CUnit/Basic.h>
#include <CUnit/CUnit.h>
#include <stdbool.h>
#include <stdio.h>

int main() {
  if (CU_initialize_registry() != CUE_SUCCESS) {
    fprintf(stderr, "Failed to initialize CUnit registry: %s\n",
            CU_get_error_msg());
    goto done;
  }

  if (!add_counter_suite() || !add_stack_suite() || !add_chip8_suite()) {
    fprintf(stderr, "Failed to add test suites: %s\n", CU_get_error_msg());
    goto cleanup;
  }

  CU_basic_set_mode(CU_BRM_NORMAL);
  CU_basic_run_tests();

cleanup:
  CU_cleanup_registry();

done:
  return CU_get_error();
}
