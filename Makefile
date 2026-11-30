# ============================================================
#  Cross-Platform Makefile
#  Supports: Linux (gcc + ncurses) and Windows (MSYS2 UCRT64)
# ============================================================

CC      = gcc
CFLAGS  = -Wextra -std=c99 -Iinclude
TARGET_BASE = email_inbox

SRC_DIR = src
INC_DIR = include
OBJ_DIR = obj

# ---------------------------------------------------------------------------
# OS Detection
# ---------------------------------------------------------------------------
ifeq ($(OS),Windows_NT)
    # Running under MSYS2 UCRT64 on Windows
    EXE_EXT   = .exe
    RM        = rm -rf
    MKDIR     = mkdir -p
    # ncurses on MSYS2 UCRT64 links as -lncurses (pdcurses not needed)
    NCURSES_INC := $(if $(MSYSTEM_PREFIX),$(MSYSTEM_PREFIX)/include/ncurses,/ucrt64/include/ncurses)
    LDFLAGS   = -lncurses -lm
    # Suppress the "checking for target system" spam from some MinGW tools
    CFLAGS   += -I$(NCURSES_INC) -D_WIN32_WINNT=0x0601 
else
    # Linux / macOS
    EXE_EXT   =
    RM        = rm -rf
    MKDIR     = mkdir -p
    LDFLAGS   = -lncurses -lm
endif

TARGET = $(TARGET_BASE)$(EXE_EXT)

# ---------------------------------------------------------------------------
# Sources & Objects
# ---------------------------------------------------------------------------
BACKEND_SRCS = $(SRC_DIR)/backend/foundation.c \
               $(SRC_DIR)/backend/history.c     \
               $(SRC_DIR)/backend/insertion.c   \
               $(SRC_DIR)/backend/search.c      \
               $(SRC_DIR)/backend/sort.c

TUI_SRCS     = $(SRC_DIR)/tui/tui.c

SRCS         = $(BACKEND_SRCS) $(TUI_SRCS)

# Map every .c under src/ → a matching .o under obj/
OBJS         = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))

# ---------------------------------------------------------------------------
# Targets
# ---------------------------------------------------------------------------
.PHONY: all run clean help

all: $(TARGET)

## Link
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "Build successful → $(TARGET)"

## Compile each source file into its object file
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@$(MKDIR) $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

## Run the binary after building
run: $(TARGET)
ifeq ($(OS),Windows_NT)
	./$(TARGET)
else
	./$(TARGET)
endif

## Remove all generated files
clean:
	$(RM) $(OBJ_DIR) $(TARGET)
	@echo "Cleaned."

## Print usage
help:
	@echo "Usage:"
	@echo "  make          - Build the project"
	@echo "  make run      - Build and run"
	@echo "  make clean    - Remove build artifacts"
	@echo "  make help     - Show this message"
