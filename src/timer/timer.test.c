#include "timer.h"
#include "timer.test.h"
#include <CUnit/CUnit.h>
#include <CUnit/TestDB.h>
#include <stdbool.h>

// ---------------------------------------------------
// TESTS
// ---------------------------------------------------

static void SetTimerSetsRemaining() {
  struct Timer timer = CreateTimer();
  unsigned char duration = 50;

  Timer_Set(&timer, duration);

  CU_ASSERT_EQUAL(timer.remaining, duration);
}

static void DecrementDecreasesRemainingByOne() {
  struct Timer timer = CreateTimer();
  unsigned char duration = 10;

  Timer_Set(&timer, duration);
  Timer_Decrement(&timer);

  CU_ASSERT_EQUAL(timer.remaining, duration - 1);
}

static void CannotDecrementPastZero() {
  struct Timer timer = CreateTimer();

  Timer_Decrement(&timer);
  CU_ASSERT_EQUAL(timer.remaining, 0);
}


// ---------------------------------------------------
// SETUP
// ---------------------------------------------------

static int InitSuite() {
  return 0;
}

static int CleanSuite() {
  return 0;
}

bool AddTimerSuite() {
  CU_pSuite suite = CU_add_suite("timer", InitSuite, CleanSuite);
  if(!suite) { // Suite creation failed
    return false;
  }


  return CU_ADD_TEST(suite, DecrementDecreasesRemainingByOne)
      && CU_ADD_TEST(suite, SetTimerSetsRemaining)
      && CU_ADD_TEST(suite, CannotDecrementPastZero);
}
