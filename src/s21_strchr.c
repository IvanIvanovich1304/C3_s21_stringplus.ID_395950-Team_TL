#include "s21_string.h"

char *s21_strchr(const char *str, int c) {
  char *res = S21_NULL;
  while (1) {
    if (*str == (char)c) {
      res = (char *)str;
      break;
    }
    if (*str == '\0') break;
    str++;
  }
  return res;
}
