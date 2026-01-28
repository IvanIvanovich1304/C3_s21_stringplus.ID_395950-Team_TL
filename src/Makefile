CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11 -I. -g
GCOV_FLAGS = -fprofile-arcs -ftest-coverage
LDFLAGS = -lcheck -lm -lpthread

# For Linux/WSL often need -lsubunit
ifeq ($(shell uname), Linux)
	LDFLAGS += -lsubunit
endif

LIB_SOURCES = s21_memchr.c s21_memcmp.c s21_memcpy.c s21_memset.c \
              s21_strncat.c s21_strchr.c s21_strncmp.c s21_strncpy.c \
              s21_strcspn.c s21_strerror.c s21_strlen.c s21_strpbrk.c \
              s21_strrchr.c s21_strstr.c s21_strtok.c s21_sprintf.c \
              s21_sscanf.c s21_to_upper.c s21_to_lower.c s21_insert.c \
              s21_trim.c

LIB_OBJECTS = $(LIB_SOURCES:.c=.o)

all: s21_string.a

s21_string.a: $(LIB_OBJECTS)
	ar rcs s21_string.a $(LIB_OBJECTS)
	ranlib s21_string.a

%.o: %.c s21_string.h
	$(CC) $(CFLAGS) -c $< -o $@

test: s21_string.a
	$(MAKE) -C common test

gcov_report: CFLAGS += $(GCOV_FLAGS)
gcov_report: clean s21_string.a
	$(CC) $(CFLAGS) common/test_main.c $(LIB_SOURCES) -o gcov_test $(LDFLAGS)
	./gcov_test
	lcov -t "gcov_test" -o test.info -c -d .
	genhtml -o report test.info
	@echo "Coverage report generated in report/index.html"

clean:
	rm -rf *.o *.a test gcov_test *.gcno *.gcda *.info report
	$(MAKE) -C common clean

rebuild: clean all

.PHONY: all test gcov_report clean rebuild
