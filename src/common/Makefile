CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11 -I../ -g
LDFLAGS = -lcheck -lm -lpthread

# For Linux/WSL often need -lsubunit
ifeq ($(shell uname), Linux)
	LDFLAGS += -lsubunit
endif

SOURCES = test_main.c
OBJECTS = $(SOURCES:.c=.o)
LIBRARY = ../s21_string.a
EXECUTABLE = ../test

$(LIBRARY):
	$(MAKE) -C .. s21_string.a

all: test

test: $(OBJECTS) $(LIBRARY)
	$(CC) $(CFLAGS) $(OBJECTS) $(LIBRARY) -o $(EXECUTABLE) $(LDFLAGS)
	$(EXECUTABLE)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o $(EXECUTABLE)

.PHONY: all test clean
