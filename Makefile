CFLAGS  += $(shell pkg-config sdl3 --cflags) -MMD -MP
LDFLAGS += $(shell pkg-config sdl3 --libs)

ALL_SRCS  := $(shell find src -name '*.c')

SRCS      := $(filter-out %.test.c,$(ALL_SRCS))
OBJS      := $(patsubst %.c,%.o,$(SRCS))

TESTS     := $(filter %.test.c,$(ALL_SRCS))
TEST_OBJS := $(patsubst %.c,%.o,$(TESTS))

DEPS      := $(OBJS:.o=.d) $(TEST_OBJS:.o=.d)

.PHONY: build run test clean

build: $(OBJS)
	$(CC) $^ -o chip8 $(LDFLAGS)

run: build
	./chip8

run-tests: $(OBJS) $(TEST_OBJS)
	$(CC) $(filter-out src/chip8.%,$^) -o $@ $(LDFLAGS) -lcunit

test: run-tests
	./run-tests

clean:
	rm -f $(OBJS) $(TEST_OBJS) $(DEPS) chip8 run-tests

-include $(DEPS)
