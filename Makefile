CFLAGS  += $(shell pkg-config sdl3 --cflags) -MMD -MP
LDFLAGS += $(shell pkg-config sdl3 --libs)

ALL_SRCS  := $(shell find src -name '*.c')

OUT       := build
BIN_OUT   := $(OUT)/bin
OBJ_OUT   := $(OUT)/obj

SRCS      := $(filter-out %.test.c,$(ALL_SRCS))
OBJS      := $(patsubst %.c,%.o,$(SRCS))

TESTS     := $(filter %.test.c,$(ALL_SRCS))
TEST_OBJS := $(patsubst %.c,%.o,$(TESTS))

DEPS      := $(OBJS:.o=.d) $(TEST_OBJS:.o=.d)

.PHONY: build build/main build/test run test clean

build:
	mkdir -p $(BIN_OUT)
	mkdir -p $(OBJ_OUT)

build/main: build $(OBJS)
	$(CC) $(filter-out build,$^) -o $(BIN_OUT)/chip8 $(LDFLAGS)
	find ./src \( -name *.o -o -name *.d -type f \) -exec mv {} $(OBJ_OUT) \;

run: build/main
	$(BIN_OUT)/chip8

build/test: build $(OBJS) $(TEST_OBJS)
	$(CC) $(filter-out src/main.c src/main.o build,$^) -o $(BIN_OUT)/run-tests $(LDFLAGS) -lcunit
	find ./src \( -name *.o -o -name *.d -type f \) -exec mv {} $(OBJ_OUT) \;

test: build/test
	$(BIN_OUT)/run-tests

clean:
	rm -f $(OBJS) $(TEST_OBJS) $(DEPS) $(OUT)

-include $(DEPS)
