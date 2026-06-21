all: clean fintrack dist

fintrack:
	mkdir -p release
	gcc -Wall -Wextra -std=c99 -Iinclude -c src/main.c -o src/main.o
	gcc -Wall -Wextra -std=c99 -Iinclude -c src/transaction.c -o src/transaction.o
	gcc -Wall -Wextra -std=c99 -Iinclude -o release/fintrack src/main.o src/transaction.o

clean:
	rm -f src/main.o
	rm -f src/transaction.o
	rm -f release/fintrack

dist:
	mkdir -p dist
	zip -r dist/fintrack.zip src include logs report Makefile

.PHONY: all clean dist