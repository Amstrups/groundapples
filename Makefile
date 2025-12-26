TARGET   = groundapples

CC      = clang
#CFLAGS 	= -MJ 'compile_commands.json' -Wall -I .
CFLAGS 	= -Wall -I .
CVER 		= -std=c11

# build directories
BIN      = build/bin
OBJ      = build/obj
SRC      = src
INCLUDE  = include

# gathers all .c files in /src
SRCS     = $(wildcard $(SRC)/*.c)
INCLUDES = $(wildcard $(INCLUDE)/*.h)
# maps SOURCES to .o variants
OBJS     = $(patsubst $(SRC)/%.c,$(OBJ)/%.o,$(SRCS))
EXE      = $(BIN)/groundapples

list:
	echo $(OBJS); echo $(SRCS); echo $(INCLUDES)

# clever compile mapping for inputs to needed object files
# %.o: includes/%.h src/%.c
$(OBJ)/%.o: $(INCLUDE)/%.h $(SRC)/%.c
	$(CC) $(CVER) $(CFLAGS) $< -o $@

# compiles object files to exec
go: 
	$(CC) $(CVER) $(CFLAGS) $(OBJS) -o $(EXE)

single:
	$(CC) $(CVER) $(CFLAGS) $(SRC)/groundapples.c -o $(EXE)

run:
	$(EXE)

