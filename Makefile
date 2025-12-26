TARGET   = groundapples

CC      = clang
#CFLAGS 	= -MJ 'compile_commands.json' -Wall -I .
CFLAGS 	= -Wall -I ./INCLUDE
CVER 		= -std=c11

# build directories
BIN      = build/bin
OBJ      = build/obj
SRC      = src
INCLUDE  = include
LIB = lib

# gathers all .c files in /src
SRCS     = $(wildcard $(SRC)/*.c)
INCLUDES = $(wildcard $(INCLUDE)/*.h)
# maps SOURCES to .o variants
OBJS     = $(patsubst $(SRC)/%.c,$(OBJ)/%.o,$(SRCS))
EXE      = $(BIN)/groundapples

GLFWFLAGS = -L$(LIB)/glfw -lglfw

simple:
	$(CC) $(CVER) $(CFLAGS) $(GLFWFLAGS) $(SRCS) -o $(EXE)

run:
	$(EXE)

