#include "s21_string.h"

// NOTE: static variable is REQUIRED by C11 standard for strtok()
// Standard specification mandates internal state between calls.
// This is the minimal scope implementation (function-local storage).
// Alternatives (extern or .h placement) would violate encapsulation more.
char *s21_strtok(char *str, const char *delim) {
  static char *last = S21_NULL;
  if (str != S21_NULL) last = str;
  char *res = S21_NULL;
  if (last != S21_NULL) {
    while (*last != '\0' && s21_strchr(delim, *last)) last++;
    if (*last != '\0') {
      res = last;
      while (*last != '\0' && !s21_strchr(delim, *last)) last++;
      if (*last != '\0') {
        *last = '\0';
        last++;
      } else {
        last = S21_NULL;
      }
    } else {
      last = S21_NULL;
    }
  }
  return res;
}
