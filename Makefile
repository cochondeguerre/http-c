# ╔══════════════════════════════════════════════════════════════════════╗
# ║  HTTP-C           — Makefile (MinGW-w64 / GCC)                       ║
# ║   a simple http server to work on static website                     ║
# ║                                                                      ║
# ║  Usage:                                                              ║
# ║    make               Build the project (debug)                      ║
# ║    make release       Build optimized release                        ║
# ║    make clean         Remove build artifacts                         ║
# ║    make run           Build and run                                  ║
# ╚══════════════════════════════════════════════════════════════════════╝

# ── Toolchain ────────────────────────────────────────────────────────────
CC       = gcc

# ── Project layout ───────────────────────────────────────────────────────
SRC_DIR  = src
BUILD_DIR= build
OBJ_DIR  = $(BUILD_DIR)/obj
BIN_DIR  = $(BUILD_DIR)/bin
TARGET   = $(BIN_DIR)/http-c.exe

# ── Source files (add new .c files here) ─────────────────────────────────
SRCS = \
	$(SRC_DIR)/main.c       \
	$(SRC_DIR)/server.c     \
	$(SRC_DIR)/mime.c

# ── Derive object file paths ────────────────────────────────────────────
OBJS = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRCS))

# ── Compiler flags ──────────────────────────────────────────────────────
CFLAGS_COMMON = -Wall -Wextra -Wpedantic -std=c11 \
				-DUNICODE -D_UNICODE \

CFLAGS_DEBUG   = $(CFLAGS_COMMON) -g -O0 -DDEBUG
CFLAGS_RELEASE = $(CFLAGS_COMMON) -O2 -DNDEBUG

# Default to debug
CFLAGS = $(CFLAGS_DEBUG)

# ── Linker flags ────────────────────────────────────────────────────────
LDFLAGS =
LIBS    = -lcomctl32 -lcomdlg32 -lgdi32 -luser32 -lkernel32 -lshell32 -lws2_32

# ══════════════════════════════════════════════════════════════════════════
# Targets
# ══════════════════════════════════════════════════════════════════════════
.PHONY: all release clean run dirs

all: dirs $(TARGET)
	@echo [OK] Build complete: $(TARGET)

release: CFLAGS = $(CFLAGS_RELEASE)
release: clean dirs $(TARGET)
	@echo [OK] Release build complete: $(TARGET)

# ── Link ─────────────────────────────────────────────────────────────────
$(TARGET): $(OBJS)
	@echo [LINK] $@
	@$(CC) $(LDFLAGS) -o $@ $^ $(LIBS)

# ── Compile C sources ───────────────────────────────────────────────────
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@echo [CC]   $<
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -c $< -o $@

# ── Compile resources ───────────────────────────────────────────────────
$(RC_OBJ): $(RC_SRC)
	@echo [RC]   $<
	@mkdir -p $(dir $@)
	@$(WINDRES) -I$(RES_DIR) $< -o $@

# ── Create build directories ────────────────────────────────────────────
dirs:
	@mkdir -p $(BIN_DIR)

# ── Clean ────────────────────────────────────────────────────────────────
clean:
	@echo [CLEAN]
	@rm -rf $(BUILD_DIR)

# ── Run ──────────────────────────────────────────────────────────────────
run: all
	@echo [RUN] $(TARGET)
	@$(TARGET) ./www 8080
