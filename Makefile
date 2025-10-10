CC = gcc
CLANG = clang
CFLAGS = -Wall -Wextra -Werror -std=c11 -g -O0
CLANG_FLAGS = -Weverything -Wno-missing-noreturn -std=c11

TARGET = todo
SOURCES = todo.c
HEADERS = todo.h
OBJECTS = $(SOURCES:.c=.o)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET)

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

check: $(SOURCES)
	$(CLANG) $(CLANG_FLAGS) -fsyntax-only $(SOURCES)

analyze: $(SOURCES)
	$(CLANG) --analyze $(CLANG_FLAGS) $(SOURCES)

tidy: $(SOURCES)
	clang-tidy $(SOURCES) -checks=* -- $(CLANG_FLAGS)

format:
	clang-format -i $(SOURCES) $(HEADERS)

clean:
	rm -f $(OBJECTS) $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: clean run check analyze tidy format


