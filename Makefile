CC     = gcc
CFLAGS = -O2 -Wall -Wextra
SRC    = $(wildcard src/*.c)
OBJ    = $(SRC:.c=.o)

quicksort: $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ)

src/%.o: src/%.c $(wildcard src/*.h)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f src/*.o quicksort resultados.csv
