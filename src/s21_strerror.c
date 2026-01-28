#include "s21_strerror.h"

#include "s21_string.h"

char *s21_strerror(int errnum) {
  static char res[256];
  const char *errors[] = ERR_LIST;

  if (errnum >= 0 && errnum <= MAX_ERROR) {
    s21_strncpy(res, errors[errnum], 255);
    res[255] = '\0';
  } else {
    char num_buf[32];
    int i = 0;
    int is_neg = 0;
    int temp_err = errnum;

#if defined(__APPLE__) || defined(__MACH__)
    const char *prefix = "Unknown error: ";
#else
    const char *prefix = "Unknown error ";
#endif

    s21_strncpy(res, prefix, 255);
    int offset = s21_strlen(res);

    if (temp_err == 0) {
      num_buf[i++] = '0';
    } else {
      if (temp_err < 0) {
        is_neg = 1;
        temp_err = -temp_err;
      }
      while (temp_err > 0) {
        num_buf[i++] = (temp_err % 10) + '0';
        temp_err /= 10;
      }
      if (is_neg) num_buf[i++] = '-';
    }

    for (int j = 0; j < i; j++) {
      res[offset + j] = num_buf[i - 1 - j];
    }
    res[offset + i] = '\0';
  }

  return res;
}
