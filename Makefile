CC		= gcc
CFLAGS 	= -Wall -Wextra -Iheaders
SRC 	= ces/main.c ces/archivador.c ces/lexer.c ces/parser.c ces/encoder.c ces/simbolos.c ces/backpatching.c
OBJ 	= $(SRC:.c=.o)
TARGET 	= ensamblador

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(TARGET)

ces/%.o: ces/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f ces/*.o $(TARGET)