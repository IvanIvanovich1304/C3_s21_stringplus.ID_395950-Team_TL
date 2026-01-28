#include <stdint.h>

#include "s21_string.h"

typedef struct {
  int star;
  int width;
  char length;
  char specifier;
} s21_scan_flags;

static int is_space(char c) {
  return (c == ' ' || c == '\t' || c == '\n' || c == '\v' || c == '\f' ||
          c == '\r');
}

static const char *skip_spaces(const char *str) {
  while (*str && is_space(*str)) str++;
  return str;
}

static unsigned long long s21_strtoull(const char *str, char **endptr,
                                       int base) {
  unsigned long long res = 0;
  int i = 0;
  if (base == 0) {
    if (str[0] == '0') {
      if (str[1] == 'x' || str[1] == 'X') {
        base = 16;
        i = 2;
      } else {
        base = 8;
        i = 1;
      }
    } else
      base = 10;
  } else if (base == 16 && str[0] == '0' && (str[1] == 'x' || str[1] == 'X'))
    i = 2;

  while (str[i]) {
    int digit = -1;
    if (str[i] >= '0' && str[i] <= '9')
      digit = str[i] - '0';
    else if (str[i] >= 'a' && str[i] <= 'f')
      digit = str[i] - 'a' + 10;
    else if (str[i] >= 'A' && str[i] <= 'F')
      digit = str[i] - 'A' + 10;

    if (digit == -1 || digit >= base) break;
    res = res * base + digit;
    i++;
  }
  if (endptr) *endptr = (char *)(str + i);
  return res;
}

static long double s21_strtold(const char *str, char **endptr) {
  long double res = 0;
  int sign = 1;
  if (*str == '-') {
    sign = -1;
    str++;
  } else if (*str == '+')
    str++;

  while (*str >= '0' && *str <= '9') {
    res = res * 10 + (*str - '0');
    str++;
  }
  if (*str == '.') {
    str++;
    long double factor = 0.1;
    while (*str >= '0' && *str <= '9') {
      res += (*str - '0') * factor;
      factor /= 10;
      str++;
    }
  }

  if (*str == 'e' || *str == 'E') {
    const char *exp_start = str;
    const char *p = str + 1;
    int exp_sign = 1;
    if (*p == '-' || *p == '+') {
      exp_sign = (*p == '-') ? -1 : 1;
      p++;
    }
    if (*p >= '0' && *p <= '9') {
      int exp_val = 0;
      while (*p >= '0' && *p <= '9') {
        exp_val = exp_val * 10 + (*p - '0');
        p++;
      }
      exp_val *= exp_sign;
      if (exp_val > 0) {
        for (int k = 0; k < exp_val; k++) res *= 10.0L;
      } else if (exp_val < 0) {
        for (int k = 0; k < -exp_val; k++) res /= 10.0L;
      }
      str = p;
    } else {
      str = exp_start;
    }
  }
  if (endptr) *endptr = (char *)str;
  return res * sign;
}

static long long s21_strtoll(const char *str, char **endptr, int base) {
  int sign = 1;
  if (*str == '-') {
    sign = -1;
    str++;
  } else if (*str == '+')
    str++;
  return sign * (long long)s21_strtoull(str, endptr, base);
}

static const char *scan_char(const char *str, s21_scan_flags f, va_list ap,
                             int *count) {
  int w = f.width ? f.width : 1;
  if (!f.star) {
    char *p = va_arg(ap, char *);
    for (int i = 0; i < w && *str; i++) p[i] = *str++;
    (*count)++;
  } else {
    for (int i = 0; i < w && *str; i++) str++;
  }
  return str;
}

static const char *scan_int(const char *str, s21_scan_flags f, va_list ap,
                            int *count) {
  char buf[1024];
  int i = 0;
  if (f.width) {
    for (; i < f.width && *str && !is_space(*str); i++) buf[i] = *str++;
  } else {
    while (*str && !is_space(*str)) buf[i++] = *str++;
  }
  buf[i] = '\0';
  if (i > 0 && !f.star) {
    int base =
        (f.specifier == 'o')
            ? 8
            : ((f.specifier == 'x' || f.specifier == 'X' || f.specifier == 'p')
                   ? 16
                   : (f.specifier == 'i' ? 0 : 10));
    if (f.specifier == 'u' || f.specifier == 'o' || f.specifier == 'x' ||
        f.specifier == 'X') {
      unsigned long long uval = s21_strtoull(buf, S21_NULL, base);
      if (f.length == 'l')
        *(unsigned long *)va_arg(ap, unsigned long *) = (unsigned long)uval;
      else if (f.length == 'h')
        *(unsigned short *)va_arg(ap, unsigned short *) = (unsigned short)uval;
      else
        *(unsigned int *)va_arg(ap, unsigned int *) = (unsigned int)uval;
    } else if (f.specifier == 'p') {
      *(void **)va_arg(ap, void **) =
          (void *)(uintptr_t)s21_strtoull(buf, S21_NULL, 16);
    } else {
      long long val = s21_strtoll(buf, S21_NULL, base);
      if (f.length == 'l')
        *(long *)va_arg(ap, long *) = (long)val;
      else if (f.length == 'h')
        *(short *)va_arg(ap, short *) = (short)val;
      else
        *(int *)va_arg(ap, int *) = (int)val;
    }
    (*count)++;
  }
  return (i > 0) ? str : S21_NULL;
}

static const char *scan_float(const char *str, s21_scan_flags f, va_list ap,
                              int *count) {
  char buf[1024];
  int i = 0;
  if (f.width) {
    for (; i < f.width && *str && !is_space(*str); i++) buf[i] = *str++;
  } else {
    while (*str && !is_space(*str)) buf[i++] = *str++;
  }
  buf[i] = '\0';
  if (i > 0 && !f.star) {
    long double val = s21_strtold(buf, S21_NULL);
    if (f.length == 'L')
      *(long double *)va_arg(ap, long double *) = val;
    else if (f.length == 'l')
      *(double *)va_arg(ap, double *) = (double)val;
    else
      *(float *)va_arg(ap, float *) = (float)val;
    (*count)++;
  }
  return (i > 0) ? str : S21_NULL;
}

static const char *scan_string(const char *str, s21_scan_flags f, va_list ap,
                               int *count) {
  if (!f.star) {
    char *p = va_arg(ap, char *);
    int i = 0;
    if (f.width) {
      for (; i < f.width && *str && !is_space(*str); i++) p[i] = *str++;
    } else {
      while (*str && !is_space(*str)) p[i++] = *str++;
    }
    p[i] = '\0';
    (*count)++;
  } else {
    if (f.width) {
      for (int i = 0; i < f.width && *str && !is_space(*str); i++) str++;
    } else {
      while (*str && !is_space(*str)) str++;
    }
  }
  return str;
}

static const char *parse_format_flags(const char *format, s21_scan_flags *f) {
  if (*format == '*') {
    f->star = 1;
    format++;
  }
  while (*format >= '0' && *format <= '9')
    f->width = f->width * 10 + (*format++ - '0');
  if (*format == 'h' || *format == 'l' || *format == 'L') f->length = *format++;
  f->specifier = *format++;
  return format;
}

static const char *process_specifier(const char *str, s21_scan_flags f,
                                     va_list ap, int *count,
                                     const char *start_str) {
  if (f.specifier != 'c' && f.specifier != 'n') str = skip_spaces(str);

  if (f.specifier == 'c') {
    str = scan_char(str, f, ap, count);
  } else if (f.specifier == 'd' || f.specifier == 'i' || f.specifier == 'u' ||
             f.specifier == 'o' || f.specifier == 'x' || f.specifier == 'X' ||
             f.specifier == 'p') {
    str = scan_int(str, f, ap, count);
  } else if (f.specifier == 'f' || f.specifier == 'e' || f.specifier == 'E' ||
             f.specifier == 'g' || f.specifier == 'G') {
    str = scan_float(str, f, ap, count);
  } else if (f.specifier == 's') {
    str = scan_string(str, f, ap, count);
  } else if (f.specifier == 'n') {
    if (!f.star) {
      int *n = va_arg(ap, int *);
      *n = (int)(str - start_str);
    }
  }
  return str;
}

int s21_sscanf(const char *str, const char *format, ...) {
  va_list ap;
  va_start(ap, format);
  int count = 0;
  const char *start_str = str;
  int stop = 0;

  while (*format && !stop) {
    if (is_space(*format)) {
      str = skip_spaces(str);
      format++;
      continue;
    }
    if (*format == '%') {
      format++;
      if (*format == '%') {
        if (*str == '%') {
          str++;
          format++;
        } else {
          stop = 1;
        }
      } else {
        s21_scan_flags f = {0};
        format = parse_format_flags(format, &f);
        str = process_specifier(str, f, ap, &count, start_str);
        if (str == S21_NULL) stop = 1;
      }
    } else {
      if (*str == *format) {
        str++;
        format++;
      } else {
        stop = 1;
      }
    }
  }
  va_end(ap);
  return count;
}
