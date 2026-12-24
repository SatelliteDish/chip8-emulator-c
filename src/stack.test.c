#include "include/stack.h"
#include <CUnit/CUnit.h>
#include <stdint.h>

// ---------------------------------------------------
// UTIL
// ---------------------------------------------------

static struct stack get_stack() {
  struct stack s;
  if (!stack__init(&s)) {
    CU_FAIL("Failed to init stack\n");
  }

  return s;
}

// ---------------------------------------------------
// TESTS
// ---------------------------------------------------

// ---------------- PUSH ---------------------
static void push_adds_item_to_end() {
  struct stack s = get_stack();

  uint16_t to_push = 123;
  if (!stack__push(&s, to_push)) {
    CU_FAIL("Failed to push to empty stack\n");
  }

  uint16_t top;
  if (!stack__peek(&s, &top)) {
    CU_FAIL("Failed to peek at top of stack\n");
  }

  CU_ASSERT_EQUAL(to_push, top);
}

static void stack_enforces_size() {
  struct stack s = get_stack();

  for (int i = 0; i < STACK_SIZE; i++) {
    CU_ASSERT_TRUE(stack__push(&s, 123));
  }

  CU_ASSERT_FALSE(stack__push(&s, 123));
}

// ---------------- POP ---------------------
static void cannot_pop_empty_stack() {
  struct stack s = get_stack();
  uint16_t popped;

  CU_ASSERT_FALSE(stack__pop(&s, &popped));
}

static void pop_returns_expected_value() {
  struct stack s = get_stack();
  for (int i = 0; i < STACK_SIZE; i++) { // fill stack
    CU_ASSERT_TRUE(stack__push(&s, i));  // Fail fast on push
  }

  for (int i = 0; i < STACK_SIZE; i++) {
    uint16_t popped;
    CU_ASSERT_TRUE(stack__pop(&s, &popped));
    CU_ASSERT_EQUAL(popped, STACK_SIZE - i - 1);
  }

  uint16_t popped;
  CU_ASSERT_FALSE(stack__pop(&s, &popped));
}

// ---------------------------------------------------
// SETUP
// ---------------------------------------------------

static int init_suite() { return 0; }

static int clean_suite() { return 0; }

bool add_stack_suite() {
  CU_pSuite suite = CU_add_suite("timer", init_suite, clean_suite);
  if (!suite) {
    return false;
  }

  return CU_ADD_TEST(suite, push_adds_item_to_end) &&
         CU_ADD_TEST(suite, stack_enforces_size) &&
         CU_ADD_TEST(suite, cannot_pop_empty_stack) &&
         CU_ADD_TEST(suite, pop_returns_expected_value);
}
