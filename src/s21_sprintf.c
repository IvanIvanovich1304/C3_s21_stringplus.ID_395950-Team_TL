#include <math.h>
#include <stdint.h>

#include "s21_string.h"

typedef struct {
  int minus;
  int plus;
  int space;
  int hash;
  int zero;
  int width;
  int precision;
  int is_precision;
  char length;
  char specifier;
} s21_flags;

static const char *parse_flags(const char *format, s21_flags *f) {
  while (*format == '-' || *format == '+' || *format == ' ' || *format == '#' ||
         *format == '0') {
    if (*format == '-')
      f->minus = 1;
    else if (*format == '+')
      f->plus = 1;
    else if (*format == ' ')
      f->space = 1;
    else if (*format == '#')
      f->hash = 1;
    else if (*format == '0')
      f->zero = 1;
    format++;
  }
  return format;
}

static const char *parse_width(const char *format, s21_flags *f, va_list ap) {
  if (*format == '*') {
    f->width = va_arg(ap, int);
    format++;
  } else {
    while (*format >= '0' && *format <= '9') {
      f->width = f->width * 10 + (*format - '0');
      format++;
    }
  }
  return format;
}

static const char *parse_precision(const char *format, s21_flags *f,
                                   va_list ap) {
  if (*format == '.') {
    f->is_precision = 1;
    format++;
    if (*format == '*') {
      f->precision = va_arg(ap, int);
      format++;
    } else {
      f->precision = 0;
      while (*format >= '0' && *format <= '9') {
        f->precision = f->precision * 10 + (*format - '0');
        format++;
      }
    }
  }
  return format;
}

static const char *parse_length(const char *format, s21_flags *f) {
  if (*format == 'h' || *format == 'l' || *format == 'L') {
    f->length = *format;
    format++;
  }
  return format;
}

static void reverse_str(char *str, int len) {
  for (int i = 0; i < len / 2; i++) {
    char tmp = str[i];
    str[i] = str[len - 1 - i];
    str[len - 1 - i] = tmp;
  }
}

static int uint_to_str(unsigned long long val, char *buf, int base, int upper) {
  int i = 0;
  if (val == 0) buf[i++] = '0';
  while (val > 0) {
    int digit = val % base;
    buf[i++] =
        (digit < 10) ? (digit + '0') : (digit - 10 + (upper ? 'A' : 'a'));
    val /= base;
  }
  buf[i] = '\0';
  reverse_str(buf, i);
  return i;
}

static void format_char(char *str, int *idx, s21_flags f, va_list ap) {
  char c = (char)va_arg(ap, int);
  int padding = f.width - 1;
  if (!f.minus)
    while (padding-- > 0) str[(*idx)++] = ' ';
  str[(*idx)++] = c;
  if (f.minus)
    while (padding-- > 0) str[(*idx)++] = ' ';
}

static void format_string(char *str, int *idx, s21_flags f, va_list ap) {
  char *s = va_arg(ap, char *);
  if (s == S21_NULL) s = "(null)";
  int len = (int)s21_strlen(s);
  if (f.is_precision && f.precision < len) len = f.precision;
  int padding = f.width - len;
  if (!f.minus)
    while (padding-- > 0) str[(*idx)++] = ' ';
  for (int i = 0; i < len; i++) str[(*idx)++] = s[i];
  if (f.minus)
    while (padding-- > 0) str[(*idx)++] = ' ';
}

static void format_int(char *str, int *idx, s21_flags f, va_list ap) {
  long long val;
  if (f.length == 'l')
    val = va_arg(ap, long);
  else if (f.length == 'h')
    val = (short)va_arg(ap, int);
  else
    val = va_arg(ap, int);

  char buf[128];
  unsigned long long uval = (val < 0) ? -val : val;
  uint_to_str(uval, buf, 10, 0);
  int len = (int)s21_strlen(buf);
  if (f.is_precision && f.precision == 0 && val == 0) len = 0;

  int prec_padding =
      (f.is_precision && f.precision > len) ? f.precision - len : 0;
  char sign = 0;
  if (val < 0)
    sign = '-';
  else if (f.plus)
    sign = '+';
  else if (f.space)
    sign = ' ';

  int total_len = len + prec_padding + (sign ? 1 : 0);
  int width_padding = (f.width > total_len) ? f.width - total_len : 0;

  if (!f.minus && (!f.zero || f.is_precision))
    while (width_padding-- > 0) str[(*idx)++] = ' ';
  if (sign) str[(*idx)++] = sign;
  if (!f.minus && f.zero && !f.is_precision)
    while (width_padding-- > 0) str[(*idx)++] = '0';
  while (prec_padding-- > 0) str[(*idx)++] = '0';
  for (int i = 0; i < len; i++) str[(*idx)++] = buf[i];
  if (f.minus)
    while (width_padding-- > 0) str[(*idx)++] = ' ';
}

static void append_uint_hash(char *str, int *idx, char spec) {
  if (spec == 'o')
    str[(*idx)++] = '0';
  else if (spec == 'x') {
    str[(*idx)++] = '0';
    str[(*idx)++] = 'x';
  } else if (spec == 'X') {
    str[(*idx)++] = '0';
    str[(*idx)++] = 'X';
  }
}

static void format_uint(char *str, int *idx, s21_flags f, va_list ap) {
  unsigned long long val;
  if (f.length == 'l')
    val = va_arg(ap, unsigned long);
  else if (f.length == 'h')
    val = (unsigned short)va_arg(ap, unsigned int);
  else
    val = va_arg(ap, unsigned int);

  int base = (f.specifier == 'o')                         ? 8
             : (f.specifier == 'x' || f.specifier == 'X') ? 16
                                                          : 10;
  int upper = (f.specifier == 'X');
  char buf[128];
  uint_to_str(val, buf, base, upper);
  int len = (int)s21_strlen(buf);
  if (f.is_precision && f.precision == 0 && val == 0) len = 0;

  int prec_padding =
      (f.is_precision && f.precision > len) ? f.precision - len : 0;
  int hash_len = (f.hash && val != 0)
                     ? ((f.specifier == 'o')                         ? 1
                        : (f.specifier == 'x' || f.specifier == 'X') ? 2
                                                                     : 0)
                     : 0;
  if (f.specifier == 'o' && f.hash && val != 0 && prec_padding > 0)
    hash_len = 0;

  int total_len = len + prec_padding + hash_len;
  int width_padding = (f.width > total_len) ? f.width - total_len : 0;

  if (!f.minus && (!f.zero || f.is_precision))
    while (width_padding-- > 0) str[(*idx)++] = ' ';
  if (f.hash && val != 0) append_uint_hash(str, idx, f.specifier);
  if (!f.minus && f.zero && !f.is_precision)
    while (width_padding-- > 0) str[(*idx)++] = '0';
  while (prec_padding-- > 0) str[(*idx)++] = '0';
  for (int i = 0; i < len; i++) str[(*idx)++] = buf[i];
  if (f.minus)
    while (width_padding-- > 0) str[(*idx)++] = ' ';
}

static void format_float(char *str, int *idx, s21_flags f, va_list ap) {
  long double val =
      (f.length == 'L') ? va_arg(ap, long double) : va_arg(ap, double);
  int prec = f.is_precision ? f.precision : 6;
  char sign = 0;
  if (val < 0) {
    sign = '-';
    val = -val;
  } else if (f.plus)
    sign = '+';
  else if (f.space)
    sign = ' ';

  val += 0.5 * pow(10, -prec);
  long double ipart;
  long double fpart = modfl(val, &ipart);

  char buf_i[128], buf_f[128];
  int len_i = uint_to_str((unsigned long long)ipart, buf_i, 10, 0);
  int len_f = 0;

  if (prec > 0 || f.hash) {
    for (int i = 0; i < prec; i++) {
      fpart *= 10;
      long double digit_ipart;
      fpart = modfl(fpart, &digit_ipart);
      buf_f[len_f++] = (int)digit_ipart + '0';
    }
  }

  int total_len =
      len_i + (len_f > 0 || f.hash ? 1 : 0) + len_f + (sign ? 1 : 0);
  int width_padding = (f.width > total_len) ? f.width - total_len : 0;

  if (!f.minus && !f.zero)
    while (width_padding-- > 0) str[(*idx)++] = ' ';
  if (sign) str[(*idx)++] = sign;
  if (!f.minus && f.zero)
    while (width_padding-- > 0) str[(*idx)++] = '0';

  for (int i = 0; i < len_i; i++) str[(*idx)++] = buf_i[i];
  if (len_f > 0 || f.hash) str[(*idx)++] = '.';
  for (int i = 0; i < len_f; i++) str[(*idx)++] = buf_f[i];

  if (f.minus)
    while (width_padding-- > 0) str[(*idx)++] = ' ';
}

static int build_exp_str(int exp, char *exp_buf) {
  int exp_abs = (exp >= 0) ? exp : -exp;
  int exp_len = 0;
  if (exp_abs == 0) {
    exp_buf[exp_len++] = '0';
    exp_buf[exp_len++] = '0';
  } else {
    int tmp = exp_abs;
    while (tmp > 0) {
      exp_buf[exp_len++] = (tmp % 10) + '0';
      tmp /= 10;
    }
    if (exp_len < 2) exp_buf[exp_len++] = '0';
    reverse_str(exp_buf, exp_len);
  }
  return exp_len;
}

static int normalize_to_exp(long double *val, int prec) {
  int exp = 0;
  if (*val != 0) {
    while (*val >= 10) {
      *val /= 10;
      exp++;
    }
    while (*val < 1) {
      *val *= 10;
      exp--;
    }
  }
  *val += 0.5 * pow(10, -prec);
  if (*val >= 10) {
    *val /= 10;
    exp++;
  }
  return exp;
}

static int format_mantissa(long double val, int prec, int hash, char *buf_i,
                           char *buf_f) {
  long double ipart;
  long double fpart = modfl(val, &ipart);
  uint_to_str((unsigned long long)ipart, buf_i, 10, 0);
  int len_f = 0;
  if (prec > 0 || hash) {
    for (int i = 0; i < prec; i++) {
      fpart *= 10;
      long double digit_ipart;
      fpart = modfl(fpart, &digit_ipart);
      buf_f[len_f++] = (int)digit_ipart + '0';
    }
  }
  return len_f;
}

static void output_exp_result(char *str, int *idx, s21_flags f, char sign,
                              char *buf_i, int len_i, char *buf_f, int len_f,
                              char e_char, char exp_sign, char *exp_buf,
                              int exp_len) {
  int total_len = (sign ? 1 : 0) + len_i + (len_f > 0 || f.hash ? 1 : 0) +
                  len_f + 1 + 1 + exp_len;
  int width_padding = (f.width > total_len) ? f.width - total_len : 0;

  if (!f.minus && !f.zero)
    while (width_padding-- > 0) str[(*idx)++] = ' ';
  if (sign) str[(*idx)++] = sign;
  if (!f.minus && f.zero)
    while (width_padding-- > 0) str[(*idx)++] = '0';
  for (int i = 0; i < len_i; i++) str[(*idx)++] = buf_i[i];
  if (len_f > 0 || f.hash) str[(*idx)++] = '.';
  for (int i = 0; i < len_f; i++) str[(*idx)++] = buf_f[i];
  str[(*idx)++] = e_char;
  str[(*idx)++] = exp_sign;
  for (int i = 0; i < exp_len; i++) str[(*idx)++] = exp_buf[i];
  if (f.minus)
    while (width_padding-- > 0) str[(*idx)++] = ' ';
}

static void format_exp(char *str, int *idx, s21_flags f, va_list ap) {
  long double val =
      (f.length == 'L') ? va_arg(ap, long double) : va_arg(ap, double);
  int prec = f.is_precision ? f.precision : 6;
  char sign = 0;
  if (val < 0) {
    sign = '-';
    val = -val;
  } else if (f.plus)
    sign = '+';
  else if (f.space)
    sign = ' ';

  int exp = normalize_to_exp(&val, prec);
  char buf_i[10], buf_f[128];
  int len_f = format_mantissa(val, prec, f.hash, buf_i, buf_f);
  int len_i = s21_strlen(buf_i);

  char exp_buf[10];
  int exp_len = build_exp_str(exp, exp_buf);
  char exp_sign = (exp >= 0) ? '+' : '-';
  char e_char = (f.specifier == 'E') ? 'E' : 'e';

  output_exp_result(str, idx, f, sign, buf_i, len_i, buf_f, len_f, e_char,
                    exp_sign, exp_buf, exp_len);
}

static int calc_exponent(long double val) {
  int exp = 0;
  long double tmp = val < 0 ? -val : val;
  if (tmp != 0) {
    while (tmp >= 10) {
      tmp /= 10;
      exp++;
    }
    while (tmp < 1) {
      tmp *= 10;
      exp--;
    }
  }
  return exp;
}

static void format_g_normal(char *str, int *idx, s21_flags f, long double val,
                            int prec, int exp) {
  f.precision = prec - exp - 1;
  f.is_precision = 1;
  char sign = 0;
  if (val < 0) {
    sign = '-';
    val = -val;
  } else if (f.plus)
    sign = '+';
  else if (f.space)
    sign = ' ';

  val += 0.5 * pow(10, -f.precision);
  long double ipart;
  long double fpart = modfl(val, &ipart);
  char buf_i[128], buf_f[128];
  int len_i = uint_to_str((unsigned long long)ipart, buf_i, 10, 0);
  int len_f = 0;

  if (f.precision > 0 || f.hash) {
    for (int i = 0; i < f.precision; i++) {
      fpart *= 10;
      long double digit_ipart;
      fpart = modfl(fpart, &digit_ipart);
      buf_f[len_f++] = (int)digit_ipart + '0';
    }
  }

  if (!f.hash)
    while (len_f > 0 && buf_f[len_f - 1] == '0') len_f--;

  int total_len =
      len_i + (len_f > 0 || f.hash ? 1 : 0) + len_f + (sign ? 1 : 0);
  int width_padding = (f.width > total_len) ? f.width - total_len : 0;

  if (!f.minus && !f.zero)
    while (width_padding-- > 0) str[(*idx)++] = ' ';
  if (sign) str[(*idx)++] = sign;
  if (!f.minus && f.zero)
    while (width_padding-- > 0) str[(*idx)++] = '0';
  for (int i = 0; i < len_i; i++) str[(*idx)++] = buf_i[i];
  if (len_f > 0 || f.hash) str[(*idx)++] = '.';
  for (int i = 0; i < len_f; i++) str[(*idx)++] = buf_f[i];
  if (f.minus)
    while (width_padding-- > 0) str[(*idx)++] = ' ';
}

static void format_g_exp(char *str, int *idx, s21_flags f, long double val,
                         int prec) {
  f.precision = prec - 1;
  f.is_precision = 1;
  char sign = 0;
  if (val < 0) {
    sign = '-';
    val = -val;
  } else if (f.plus)
    sign = '+';
  else if (f.space)
    sign = ' ';

  int e = normalize_to_exp(&val, f.precision);
  char buf_i[10], buf_f[128];
  int len_f = format_mantissa(val, f.precision, f.hash, buf_i, buf_f);
  int len_i = s21_strlen(buf_i);

  if (!f.hash)
    while (len_f > 0 && buf_f[len_f - 1] == '0') len_f--;

  char exp_buf[10];
  int exp_len = build_exp_str(e, exp_buf);
  char exp_sign = (e >= 0) ? '+' : '-';
  char e_char = (f.specifier == 'G') ? 'E' : 'e';

  output_exp_result(str, idx, f, sign, buf_i, len_i, buf_f, len_f, e_char,
                    exp_sign, exp_buf, exp_len);
}

static void format_g(char *str, int *idx, s21_flags f, va_list ap) {
  long double val =
      (f.length == 'L') ? va_arg(ap, long double) : va_arg(ap, double);
  int prec = f.is_precision ? f.precision : 6;
  if (prec == 0) prec = 1;
  int exp = calc_exponent(val);

  if (exp >= -4 && exp < prec) {
    format_g_normal(str, idx, f, val, prec, exp);
  } else {
    format_g_exp(str, idx, f, val, prec);
  }
}

static void format_ptr(char *str, int *idx, s21_flags f, va_list ap) {
  void *p = va_arg(ap, void *);
  if (p == S21_NULL) {
    char *s = "(nil)";
    for (int i = 0; s[i]; i++) str[(*idx)++] = s[i];
  } else {
    char buf[128];
    uint_to_str((unsigned long long)(uintptr_t)p, buf, 16, 0);
    int len = (int)s21_strlen(buf);
    int total_len = len + 2;
    int padding = f.width - total_len;
    if (!f.minus)
      while (padding-- > 0) str[(*idx)++] = ' ';
    str[(*idx)++] = '0';
    str[(*idx)++] = 'x';
    for (int i = 0; i < len; i++) str[(*idx)++] = buf[i];
    if (f.minus)
      while (padding-- > 0) str[(*idx)++] = ' ';
  }
}

int s21_sprintf(char *str, const char *format, ...) {
  va_list ap;
  va_start(ap, format);
  int idx = 0;
  while (*format) {
    if (*format == '%') {
      format++;
      if (*format == '%') {
        str[idx++] = '%';
        format++;
        continue;
      }
      s21_flags f = {0};
      format = parse_flags(format, &f);
      format = parse_width(format, &f, ap);
      format = parse_precision(format, &f, ap);
      format = parse_length(format, &f);
      f.specifier = *format;
      if (f.specifier == 'c')
        format_char(str, &idx, f, ap);
      else if (f.specifier == 's')
        format_string(str, &idx, f, ap);
      else if (f.specifier == 'd' || f.specifier == 'i')
        format_int(str, &idx, f, ap);
      else if (f.specifier == 'u' || f.specifier == 'o' || f.specifier == 'x' ||
               f.specifier == 'X')
        format_uint(str, &idx, f, ap);
      else if (f.specifier == 'f')
        format_float(str, &idx, f, ap);
      else if (f.specifier == 'e' || f.specifier == 'E')
        format_exp(str, &idx, f, ap);
      else if (f.specifier == 'g' || f.specifier == 'G')
        format_g(str, &idx, f, ap);
      else if (f.specifier == 'p')
        format_ptr(str, &idx, f, ap);
      else if (f.specifier == 'n') {
        int *n = va_arg(ap, int *);
        *n = idx;
      }
      format++;
    } else
      str[idx++] = *format++;
  }
  str[idx] = '\0';
  va_end(ap);
  return idx;
}
