CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -Iinclude
LDFLAGS = -lncurses

TARGET = email_inbox

SRC_DIR = src
INC_DIR = include
OBJ_DIR = obj

BACKEND_SRCS = $(SRC_DIR)/backend/foundation.c \
               $(SRC_DIR)/backend/insertion.c \
               $(SRC_DIR)/backend/search.c \
               $(SRC_DIR)/backend/sort.c

TUI_SRCS     = $(SRC_DIR)/tui/tui.c

MAIN_SRC     = $(SRC_DIR)/main.c

SRCS         = $(BACKEND_SRCS) $(TUI_SRCS) $(MAIN_SRC)
OBJS         = $(patsubst $(SRC_DIR)/%.o, $(OBJ_DIR)/%.o, $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS)))

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(OBJ_DIR) $(TARGET) fake_input.txt

.PHONY: all run clean
