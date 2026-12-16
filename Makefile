CC = gcc

CFLAGS = -O2 -g -Iinclude -DQM_USEFLOATS
GLFLAGS = -lglfw -lGL -ldl -lm -lpthread -lX11

BUILD = build
SRC = src
TEST = tests
TARGET = $(BUILD)/q
TEST_TARGET ?= testqm


OBJS := \
$(BUILD)/glad.o \
$(BUILD)/main.o \


.PHONY: clean run test
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(CFLAGS) $(GLFLAGS)

$(BUILD)/%.o: $(SRC)/%.c
	@mkdir -p $(BUILD)
	$(CC) -c $< -o $@ $(CFLAGS) $(GLFLAGS)

clean:
	rm -rf build
	rm -f $(OBJS) $(TARGET)
	rm -f tests/$(TEST_TARGET)

run: $(TARGET)
	WAYLAND_DISPLAY= ./$(TARGET)

# usage: make test TEST_TARGET=test source file name
# example: make test TEST_TARGET=testqm
test:
	$(CC) tests/$(SRC)/$(TEST_TARGET).c -o tests/$(TEST_TARGET) -Iinclude -lm
	./tests/$(TEST_TARGET)
