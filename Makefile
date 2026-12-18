CC = gcc

CFLAGS := -O2 -g -Iinclude -DQM_USEFLOATS
LDLIBS_GL := -lglfw -lGL -ldl -lpthread -lX11
LDLIBS := -lm

SRC_DIR := src
BUILD_DIR := build
TESTS_DIR := tests
TARGET = $(BUILD_DIR)/quagmire

SRCS := $(wildcard $(SRC_DIR)/*.c)
SRC_OBJS := $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRCS))

TEST_SRCS := $(wildcard $(TESTS_DIR)/*.c)
TEST_BINS := $(patsubst $(TESTS_DIR)/%.c,$(BUILD_DIR)/$(TESTS_DIR)/%,$(TEST_SRCS))


.PHONY: all clean run test
all: $(TARGET)

$(TARGET): $(SRC_OBJS) | $(BUILD_DIR)
	@$(CC) $^ -o $@ $(CFLAGS) $(LDLIBS) $(LDLIBS_GL)
	@echo "BUILT:  $@"

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	@echo "COMPILING:  $<"
	@$(CC) -c $< -o $@ $(CFLAGS) $(LDLIBS_GL) $(LDLIBS)
	

test: $(TEST_BINS)
	@for test in $<; do \
		echo "RUNNING:  $$test"; \
		./$$test || exit 1; \
	done
	

$(BUILD_DIR)/$(TESTS_DIR)/%: $(TESTS_DIR)/%.c | $(BUILD_DIR)/$(TESTS_DIR)
	@echo "BUILDING:  $@"
	@$(CC) $^ -o $@ $(CFLAGS) $(LDLIBS)

$(BUILD_DIR) $(BUILD_DIR)/$(TESTS_DIR):
	@mkdir -p $@

clean:
	@rm -rf $(BUILD_DIR)

run: $(TARGET)
	@WAYLAND_DISPLAY= ./$(TARGET)
