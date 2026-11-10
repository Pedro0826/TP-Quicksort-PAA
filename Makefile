CC     = gcc
CFLAGS = -O2 -Wall -Wextra
LDFLAGS= -Wl,--stack,67108864
SRC    = $(wildcard src/*.c)
OBJ    = $(SRC:.c=.o)

all: quicksort

quicksort: $(OBJ)
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(OBJ)

src/%.o: src/%.c $(wildcard src/*.h)
	$(CC) $(CFLAGS) -c $< -o $@

graficos:
	python scripts/gerar_graficos.py

artigo:
	cd artigo && pdflatex -interaction=nonstopmode artigo.tex && bibtex artigo && pdflatex -interaction=nonstopmode artigo.tex && pdflatex -interaction=nonstopmode artigo.tex

clean:
	rm -f src/*.o quicksort quicksort.exe resultados.csv
	rm -f artigo/*.aux artigo/*.bbl artigo/*.blg artigo/*.log artigo/*.out
