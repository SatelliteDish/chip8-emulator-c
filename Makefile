CFLAGS  += $(shell pkg-config sdl3 --cflags) -MMD -MP
LDFLAGS += $(shell pkg-config sdl3 --libs)

ALL_SRCS  := $(shell find src -name '*.c')
SRCS      := $(filter-out %.test.c,$(ALL_SRCS))
OBJS      := $(patsubst %.c,%.o,$(SRCS))

DEPS      := $(OBJS:.o=.d) $(TEST_OBJS:.o=.d)

TESTS     := $(filter %.test.c,$(ALL_SRCS))
TEST_OBJS := $(patsubst %.c,%.o,$(TESTS))

OUT       := build
BIN_OUT   := $(OUT)/bin
OBJ_OUT   := $(OUT)/obj

.PHONY: all clean bin test run run/test

all: bin test

$(OUT):
	mkdir -p $(BIN_OUT)
	mkdir -p $(OBJ_OUT)

bin: $(OUT) $(OBJS)
	$(CC) $(filter-out build,$^) -o $(BIN_OUT)/chip8 $(LDFLAGS)
	find ./src \( -name *.o -o -name *.d -type f \) -exec mv {} $(OBJ_OUT) \;


debug: $(OUT) $(OBJS)
	$(CC) $(filter-out build,$^) -Og -ggdb -g -o $(BIN_OUT)/chip8-debug $(LDFLAGS)
	find ./src \( -name *.o -o -name *.d -type f \) -exec mv {} $(OBJ_OUT) \;

run: bin
	$(BIN_OUT)/chip8

test: $(OUT) $(OBJS) $(TEST_OBJS)
	$(CC) $(filter-out src/main.c src/main.o $(OUT),$^) -o $(BIN_OUT)/run-tests $(LDFLAGS) -lcunit
	find ./src \( -name *.o -o -name *.d -type f \) -exec mv {} $(OBJ_OUT) \;

run/test: test
	$(BIN_OUT)/run-tests

clean:
	rm -f $(OBJS) $(TEST_OBJS) $(DEPS)
	rm -rf $(OUT)

-include $(DEPS)
