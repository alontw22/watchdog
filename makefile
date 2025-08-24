# ==============================
# Portable Makefile
# ==============================

ROOT       := $(abspath $(dir $(lastword $(MAKEFILE_LIST))))
SRC_DIR    := $(ROOT)/src
INC_DIR    := $(ROOT)/include
TEST_DIR   := $(ROOT)/test
BUILD_DIR  := $(ROOT)/build
MODE_FILE  := $(BUILD_DIR)/.last_mode

# Default mode = debug
MODE ?= $(shell if [ -f "$(MODE_FILE)" ]; then cat "$(MODE_FILE)"; else echo debug; fi)


ifneq ($(MODE),debug)
ifneq ($(MODE),release)
$(error MODE must be 'debug' or 'release' (got '$(MODE)'))
endif
endif

CC         := gcc
CSTD       := -std=c11
WARN       := -Wall -Wextra -Wpedantic -Werror=implicit-function-declaration
CFLAGS_CMN := -fPIC $(CSTD) $(WARN) -pthread -I$(INC_DIR)
CFLAGS_DBG := $(CFLAGS_CMN) -g -O0
CFLAGS_REL := $(CFLAGS_CMN) -DNDEBUG -O3
LDFLAGS_SO := -shared
LDLIBS     := -pthread

ifeq ($(MODE),debug)
  CFLAGS_MODE := $(CFLAGS_DBG)
else
  CFLAGS_MODE := $(CFLAGS_REL)
endif

LIB_BASENAME := data_structers
OBJ_DIR   := $(BUILD_DIR)/$(MODE)
OBJS_MODE := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(wildcard $(SRC_DIR)/*.c))
LIB_MODE  := $(BUILD_DIR)/lib_$(LIB_BASENAME)_$(MODE).so

TEST_SOURCES := $(wildcard $(TEST_DIR)/*.c)
TEST_BINS    := $(patsubst $(TEST_DIR)/%.c,$(BUILD_DIR)/%.out,$(TEST_SOURCES))

.PHONY: all debug release lib test run clean show

# ================= Targets =================

all: lib test

debug:
	@$(MAKE) MODE=debug lib test

release:
	@$(MAKE) MODE=release lib test

lib: record-mode $(LIB_MODE)

test: lib $(TEST_BINS)

run:
	@echo "Running user_watchdog (MODE=$(MODE)) from $(BUILD_DIR)..."
	@cd $(BUILD_DIR) && ./user_watchdog.out

clean:
	rm -rf $(BUILD_DIR)

show:
	@echo "MODE=$(MODE)"
	@echo "OBJ_DIR=$(OBJ_DIR)"
	@echo "LIB_MODE=$(LIB_MODE)"

# ================= Rules =================

record-mode: | $(BUILD_DIR)
	@echo "$(MODE)" > "$(MODE_FILE)"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS_MODE) -c $< -o $@

$(LIB_MODE): $(OBJS_MODE) | $(BUILD_DIR)
	$(CC) $(LDFLAGS_SO) -o $@ $^ $(LDLIBS)

$(BUILD_DIR)/%.out: $(TEST_DIR)/%.c $(LIB_MODE) | $(BUILD_DIR)
	$(CC) $(CFLAGS_MODE) $< -L$(BUILD_DIR) -l_$(LIB_BASENAME)_$(MODE) \
		-Wl,-rpath,'$$ORIGIN' $(LDLIBS) -o $@

$(BUILD_DIR) $(OBJ_DIR):
	mkdir -p $@

