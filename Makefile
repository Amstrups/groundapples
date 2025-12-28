TARGET   = groundapples

UNAME_S = $(shell uname -s)

CC = clang
CFLAGS = -std=c11 -O3 -g -Wall -Wextra -Wpedantic -Wstrict-aliasing
CFLAGS += -Wno-pointer-arith -Wno-newline-eof -Wno-unused-parameter -Wno-gnu-statement-expression
CFLAGS += -Wno-gnu-compound-literal-initializer -Wno-gnu-zero-variadic-macro-arguments
CFLAGS += -Ilib/glfw/include -Ilib/glad/include

LDFLAGS = lib/glad/src/glad.o lib/glfw/src/libglfw3.a
LDFLAGS += -lm

# Old flags
#CFLAGS += -Ilib/cglm/include  -Ilib/glfw/include -Ilib/stb -Ilib/noise -fbracket-depth=1024
#LDFLAGS =  lib/cglm/libcglm.a lib/glfw/src/libglfw3.a lib/noise/libnoise.a -lm

# GLFW required frameworks on OSX
ifeq ($(UNAME_S), Darwin)
	LDFLAGS += -framework Cocoa -framework OpenGL -framework IOKit -framework QuartzCore
endif

ifeq ($(UNAME_S), Linux)
	LDFLAGS += -ldl -lpthread
endif
BIN  = build/bin
OBJ  = build/obj

SRC  = $(wildcard src/**/*.c) $(wildcard src/*.c) $(wildcard src/**/**/*.c) $(wildcard src/**/**/**/*.c)
# OBJ  = $(SRC:.c=.o)
OBJS = $(patsubst $(SRC)/%.c,$(OBJ)/%.o,$(SRC))

.PHONY: all clean

all: dirs libs game

libs:
	cd lib/glfw && cmake . && make
	cd lib/glad && $(CC) -o src/glad.o -Iinclude -c src/gl.c
	#cd lib/cglm && cmake . -DCGLM_STATIC=ON && make
	#cd lib/noise && make

dirs:
	mkdir -p ./$(BIN)

run: all
	$(BIN)/$(TARGET)

game: $(OBJS)
	$(CC) -o $(BIN)/$(TARGET) $^ $(LDFLAGS)

game2: $(OBJS)
	$(CC) -o $(BIN)/$(TARGET) $^ && $(BIN)/$(TARGET)

%.o: %.c
	$(CC) -o $@ -c $< $(CFLAGS)

clean:
	rm -rf $(BIN) $(OBJ)
