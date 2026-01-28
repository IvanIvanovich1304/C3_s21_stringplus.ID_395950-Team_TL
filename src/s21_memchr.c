#include "s21_string.h"

void *s21_memchr(const void *str, int c, s21_size_t n) {
  const unsigned char *p = (const unsigned char *)str;
  void *res = S21_NULL;
  for (s21_size_t i = 0; i < n; i++) {
    if (p[i] == (unsigned char)c) {
      res = (void *)(p + i);
      break;
    }
  }
  return res;
}
