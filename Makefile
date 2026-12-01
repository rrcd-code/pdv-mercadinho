# Makefile do PDV Mercadinho
# Linux/macOS/MSYS2: make        | Windows (MinGW): mingw32-make
# Alvos: all (padrao), run, test, clean

CC      = gcc
CFLAGS  = -std=c99 -Wall -Wextra -pedantic -Iinclude
SRC     = $(wildcard src/*.c)
HEADERS = $(wildcard include/*.h)

ifeq ($(OS),Windows_NT)
    TARGET = build/pdv.exe
    MKDIR  = if not exist build mkdir build
    RM     = if exist build rmdir /s /q build
else
    TARGET = build/pdv
    MKDIR  = mkdir -p build
    RM     = rm -rf build
endif

.PHONY: all run test clean

all: $(TARGET)

$(TARGET): $(SRC) $(HEADERS)
	@$(MKDIR)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

test: $(TARGET)
	sh tests/executar_testes.sh

clean:
	@$(RM)
