#include "include/counter.h"
#include "include/counter.test.h"
#include <CUnit/CUnit.h>
#include <CUnit/TestDB.h>
#include <stdbool.h>

// ---------------------------------------------------
// TESTS
// ---------------------------------------------------

static void SetTimerSetsRemaining() {
  struct counter c = counter__new();
  unsigned char duration = 50;

  counter__set(&c, duration);

  CU_ASSERT_EQUAL(c.remaining, duration);
}

static void DecrementDecreasesRemainingByOne() {
  struct counter c = counter__new();
  unsigned char duration = 10;

  counter__set(&c, duration);
  counter__decrement(&c);

  CU_ASSERT_EQUAL(c.remaining, duration - 1);
}

static void CannotDecrementPastZero() {
  struct counter c = counter__new();

  counter__decrement(&c);
  CU_ASSERT_EQUAL(c.remaining, 0);
}

// ---------------------------------------------------
// SETUP
// ---------------------------------------------------

static int InitSuite() { return 0; }

static int CleanSuite() { return 0; }

bool add_counter_suite() {
  CU_pSuite suite = CU_add_suite("timer", InitSuite, CleanSuite);
  if (!suite) { // Suite creation failed
    return false;
  }

  return CU_ADD_TEST(suite, DecrementDecreasesRemainingByOne) &&
         CU_ADD_TEST(suite, SetTimerSetsRemaining) &&
         CU_ADD_TEST(suite, CannotDecrementPastZero);
}
