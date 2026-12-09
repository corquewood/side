CC = gcc

CFLAGS = -O2 -g -Iinclude
GLFLAGS = -lglfw -lGL -ldl -lm -lpthread -lX11

BUILD = build
SRC = src
TARGET = $(BUILD)/q


OBJS := \
$(BUILD)/glad.o \
$(BUILD)/qmath.o \
$(BUILD)/main.o \


.PHONY: clean run
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(CFLAGS) $(GLFLAGS)

$(BUILD)/%.o: $(SRC)/%.c
	@mkdir -p build
	$(CC) -c $< -o $@ $(CFLAGS) $(GLFLAGS)


clean:
	rm -rf build
	rm -f $(OBJS) $(TARGET)

run: $(TARGET)
	WAYLAND_DISPLAY= ./$(TARGET)