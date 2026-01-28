#include "s21_string.h"

char *s21_strstr(const char *haystack, const char *needle) {
  char *res = S21_NULL;
  s21_size_t needle_len = s21_strlen(needle);
  if (needle_len == 0) {
    res = (char *)haystack;
  } else {
    while (*haystack != '\0') {
      if (s21_strncmp(haystack, needle, needle_len) == 0) {
        res = (char *)haystack;
        break;
      }
      haystack++;
    }
  }
  return res;
}
