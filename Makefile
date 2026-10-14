TARGET   = groundapples

CC      = clang    
CFLAGS 	= -MJ 'compile_commands.json' -std=c11 -Wall -I .

# build directories
BIN      = build/bin
OBJ      = build/obj
SRC      = src
INCLUDE = src/include

# gathers all .c files in /src
SRCS     = $(wildcard $(SRC)/*.c)
INCLUDES = $(wildcard $(INCLUDE)/*.h)
# maps SOURCES to .o variants
OBJS     = $(patsubst $(SRC)/%.c,$(OBJ)/%.o,$(SRCS))
EXE      = $(BIN)/groundapples

.PHONY: all clean

all: dirs go

clean: 
	rm -rf $(BIN) $(OBJ)

dirs:
	mkdir -p ./$(BIN) 

list:
	echo $(OBJS)

# clever compile mapping for inputs to needed object files
# %.o: src/includes/%.h src/%.c
$(OBJ)/%.o: $(INCLUDE)/%.h $(SRC)/%.c
	echo "{$<}"
#$(CC) $(CFLAGS) $< -o $@

# compiles object files to exec
go: 
	$(CC) $(CFLAGS) $(SRCS) $(INCLUDES) -o $(EXE)

run:
	$(EXE)
	
######


# SOURCES  := $(wildcard $(SRC)/*.c)
# OBJECTS  := $(SOURCES:%.c=$(OBJ)/%.o)
# 
# 
# $(BINDIR)/$(TARGET): $(OBJECTS)
#     @$(LINKER) $(OBJECTS) $(LFLAGS) -o $@
#     @echo "Linking complete!"
# 
# $(OBJECTS): $(OBJDIR)/%.o : $(SRCDIR)/%.c
#     @$(CC) $(CFLAGS) -c $< -o $@
#     @echo "Compiled "$<" successfully!"
