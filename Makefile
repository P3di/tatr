CC = cc
CFLAGS = -Ithirdparty -Wall -Wextra
LDFLAGS = 
TARGET = tatr

SRC = src/tatr.c

BIN = build/$(TARGET)

main:
	mkdir -p build
	$(CC) $(CFLAGS) -o $(BIN) $(SRC) $(LDFLAGS)

run: main
	./$(BIN)

.PHONY: run

clean:
	rm -rf build
