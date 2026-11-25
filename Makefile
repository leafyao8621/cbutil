CC          = gcc
PREFIX      = $(HOME)/.local
BASE_CFLAGS = -Wall -Wextra -Werror -pedantic -fPIC
CPPFLAGS    = -Iinclude -I$(PREFIX)/include -MMD -MP
LDFLAGS     = -Llib -L$(PREFIX)/lib

MODE ?= debug
ifeq ($(MODE), release)
    CFLAGS    = $(BASE_CFLAGS) -Os -DNDEBUG
    BUILD_DIR = build/release
else
    CFLAGS    = $(BASE_CFLAGS) -O0 -g
    BUILD_DIR = build/debug
endif

SRC      = $(wildcard src/*.c) $(wildcard src/*/*.c)
OBJ      = $(patsubst src/%.c, $(BUILD_DIR)/%.o, $(SRC))
DEP      = $(OBJ:.o=.d)

MAIN_OBJ = $(BUILD_DIR)/main.o
LIB_OBJ  = $(filter-out $(MAIN_OBJ), $(OBJ))

INCLUDE  = include/cbutil
BIN      = cbutil
LIBS     = -lcontainers -lriffutil

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S), Darwin)
    LIB_EXT      = dylib
    SHARED_FLAGS = -dynamiclib -install_name @rpath/libcbutil.dylib
    RPATH_FLAGS  = -Wl,-rpath,@loader_path/lib -Wl,-rpath,$(PREFIX)/lib
    STRIP_CMD    = strip -x
else
    LIB_EXT      = so
    SHARED_FLAGS = -shared
    RPATH_FLAGS  = -Wl,-rpath,'$$ORIGIN/lib' -Wl,-rpath,$(PREFIX)/lib
    STRIP_CMD    = strip --strip-unneeded
endif

LIB = lib/libcbutil.$(LIB_EXT)

all: $(BIN)

release:
	@$(MAKE) MODE=release all

$(BUILD_DIR)/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

-include $(DEP)

$(LIB): $(LIB_OBJ)
	@mkdir -p lib
	$(CC) $(SHARED_FLAGS) $(LDFLAGS) -o $@ $^ $(LIBS)

$(BIN): $(MAIN_OBJ) $(LIB)
	$(CC) $(CFLAGS) $(MAIN_OBJ) $(LDFLAGS) -o $@ -lcbutil $(LIBS) $(RPATH_FLAGS)

.PHONY: all release clean valgrind install uninstall
clean:
	@rm -rf build lib $(BIN)

valgrind:
	@$(MAKE) MODE=debug all
	@valgrind -s --leak-check=full --show-leak-kinds=all ./$(BIN)

install:
	@$(MAKE) MODE=release all
	@mkdir -p $(PREFIX)/include $(PREFIX)/lib $(PREFIX)/bin
	@cp -r $(INCLUDE) $(PREFIX)/include/
	@cp $(LIB) $(PREFIX)/lib/
	@cp $(BIN) $(PREFIX)/bin/
	@$(STRIP_CMD) $(PREFIX)/lib/libcbutil.$(LIB_EXT) $(PREFIX)/bin/$(BIN)

uninstall:
	@rm -rf $(PREFIX)/include/cbutil
	@rm -f $(PREFIX)/lib/libcbutil.so $(PREFIX)/lib/libcbutil.dylib
	@rm -f $(PREFIX)/bin/$(BIN)
