CC=clang

SDL_CFLAGS := $(patsubst -I%,-isystem %,$(shell pkgconf --cflags sdl3))
SDL_LIBS   := $(shell pkgconf --libs sdl3 sdl3-ttf sdl3-image)

CFLAGS :=                # start empty
CFLAGS += -g             # debug info for gdb/lldb
CFLAGS += -O0            # no optimization, still debuggable
CFLAGS += -std=c11       # use the C11 standard
CFLAGS += -Wall          # common warnings
CFLAGS += -Wextra        # extra warnings
CFLAGS += -Wpedantic     # strict ISO C compliance
CFLAGS += -Werror        # treat warnings as errors
CFLAGS += -Wshadow       # warn on shadowed variables
CFLAGS += -Wconversion   # warn on lossy implicit conversions
CFLAGS += -Wundef        # warn on undefined macros in #if
CFLAGS += -Wformat=2     # strict printf/scanf format checks
CFLAGS += -fsanitize=address,undefined -fno-omit-frame-pointer
CFLAGS += $(SDL_CFLAGS)

LDFLAGS :=
LDFLAGS += -fsanitize=address,undefined   # link the sanitizer runtimes

SRC=src
OBJ=obj
SRCS=$(wildcard $(SRC)/*.c)
OBJS=$(patsubst $(SRC)/%.c, $(OBJ)/%.o, $(SRCS))
BINDIR=bin
BIN=$(BINDIR)/game

all: run

build: $(BIN)

run: $(BIN)
	./$(BIN)

$(BIN):$(OBJS)
	@echo "LD  $@"
	@$(CC) $(CFLAGS) $(OBJS) -o $@ $(LDFLAGS) $(SDL_LIBS)

$(OBJ)/%.o:$(SRC)/%.c compile_flags.txt
	@echo "CC  $<"
	@$(CC) $(CFLAGS) -c $< -o $@

compile_flags.txt: makefile
	@printf '%s\n' $(CFLAGS) > $@

clean:
	@echo "Removing all except source files"
	rm -rf $(BINDIR)/* $(OBJ)/*