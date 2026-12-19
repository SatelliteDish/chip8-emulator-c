#include "timer/timer.test.h"
#include <CUnit/CUnit.h>
#include <CUnit/Basic.h>
#include <stdio.h>
#include <stdbool.h>



int main() {
  if(CU_initialize_registry() != CUE_SUCCESS) {
    fprintf(stderr, "Failed to initialize CUnit registry: %s\n", CU_get_error_msg());
    goto done;
  }

  if(!AddTimerSuite()) {
    fprintf(stderr, "Failed to add test suites: %s\n", CU_get_error_msg());
    goto cleanup;
  }

  CU_basic_set_mode(CU_BRM_NORMAL);
  CU_basic_run_tests();

cleanup:
  CU_cleanup_registry();

done:
  return  CU_get_error();
}
