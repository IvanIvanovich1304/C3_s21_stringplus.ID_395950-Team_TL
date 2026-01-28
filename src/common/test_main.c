#include <check.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"

#define GREEN "\033[0;32m"
#define RESET "\033[0m"
#define YELLOW "\033[1;33m"
#define CYAN "\033[0;36m"

void print_test_header(const char *name, const char *desc) {
  printf("\n" YELLOW "=== %s ===" RESET "\n", name);
  printf(CYAN "Description: %s" RESET "\n", desc);
}

START_TEST(test_s21_strlen) {
  print_test_header("s21_strlen", "Calculates the length of a string.");
  printf("  - Command: `s21_strlen(\"Hello\")`: ");
  ck_assert_int_eq(s21_strlen("Hello"), strlen("Hello"));
  printf(GREEN "OK" RESET "\n");
}
END_TEST

START_TEST(test_s21_memchr) {
  print_test_header(
      "s21_memchr",
      "Searches for the first occurrence of a character in memory.");
  char *s = "Hello World";
  printf("  - Command: `s21_memchr(\"Hello World\", 'e', 5)`: ");
  ck_assert_ptr_eq(s21_memchr(s, 'e', 5), memchr(s, 'e', 5));
  printf(GREEN "OK" RESET "\n");
}
END_TEST

START_TEST(test_s21_memcmp) {
  print_test_header("s21_memcmp", "Compares two blocks of memory.");
  printf("  - Command: `s21_memcmp(\"Hello\", \"Hella\", 5)`: ");
  ck_assert_int_eq(s21_memcmp("Hello", "Hella", 5) > 0,
                   memcmp("Hello", "Hella", 5) > 0);
  printf(GREEN "OK" RESET "\n");
}
END_TEST

START_TEST(test_s21_memcpy) {
  print_test_header("s21_memcpy", "Copies a block of memory from src to dest.");
  char d1[10], d2[10], *s = "Hello";
  printf("  - Command: `s21_memcpy(dest, \"Hello\", 5)`: ");
  ck_assert_ptr_eq(s21_memcpy(d1, s, 5), d1);
  memcpy(d2, s, 5);
  ck_assert_mem_eq(d1, d2, 5);
  printf(GREEN "OK" RESET "\n");
}
END_TEST

START_TEST(test_s21_memset) {
  print_test_header("s21_memset", "Fills memory with a constant byte.");
  char d1[10], d2[10];
  printf("  - Command: `s21_memset(dest, 'a', 5)`: ");
  ck_assert_ptr_eq(s21_memset(d1, 'a', 5), d1);
  memset(d2, 'a', 5);
  ck_assert_mem_eq(d1, d2, 5);
  printf(GREEN "OK" RESET "\n");
}
END_TEST

START_TEST(test_s21_strncat) {
  print_test_header("s21_strncat",
                    "Appends n characters from src to dest string.");
  char d1[20] = "Hello", d2[20] = "Hello";
  char *s = " World";
  printf("  - Command: `s21_strncat(dest, \" World\", 3)`: ");
  ck_assert_ptr_eq(s21_strncat(d1, s, 3), d1);
  strncat(d2, s, 3);
  ck_assert_str_eq(d1, d2);
  printf(GREEN "OK" RESET "\n");
}
END_TEST

START_TEST(test_s21_strchr) {
  print_test_header("s21_strchr",
                    "Locates the first occurrence of a character in string.");
  printf("  - Command: `s21_strchr(\"Hello\", 'e')`: ");
  ck_assert_ptr_eq(s21_strchr("Hello", 'e'), strchr("Hello", 'e'));
  printf(GREEN "OK" RESET "\n");
}
END_TEST

START_TEST(test_s21_strncmp) {
  print_test_header("s21_strncmp",
                    "Compares up to n characters of two strings.");
  printf("  - Command: `s21_strncmp(\"Hello\", \"Hella\", 5)`: ");
  ck_assert_int_eq(s21_strncmp("Hello", "Hella", 5) > 0,
                   strncmp("Hello", "Hella", 5) > 0);
  printf(GREEN "OK" RESET "\n");
}
END_TEST

START_TEST(test_s21_strncpy) {
  print_test_header("s21_strncpy", "Copies up to n characters of a string.");
  char d1[10] = {0}, d2[10] = {0};
  char *src = "Hello";
  /* Use volatile to prevent compiler warnings about truncation */
  volatile size_t n = 5;
  printf("  - Command: `s21_strncpy(dest, \"Hello\", 5)`: ");
  ck_assert_ptr_eq(s21_strncpy(d1, src, n), d1);
  strncpy(d2, src, n);
  ck_assert_mem_eq(d1, d2, 10);
  printf(GREEN "OK" RESET "\n");
}
END_TEST

START_TEST(test_s21_strcspn) {
  print_test_header(
      "s21_strcspn",
      "Calculates length of segment NOT containing chars from filter.");
  printf("  - Command: `s21_strcspn(\"Hello\", \"le\")`: ");
  ck_assert_int_eq(s21_strcspn("Hello", "le"), strcspn("Hello", "le"));
  printf(GREEN "OK" RESET "\n");
}
END_TEST

START_TEST(test_s21_strpbrk) {
  print_test_header(
      "s21_strpbrk",
      "Finds the first character in string that matches any in filter.");
  printf("  - Command: `s21_strpbrk(\"Hello\", \"le\")`: ");
  ck_assert_ptr_eq(s21_strpbrk("Hello", "le"), strpbrk("Hello", "le"));
  printf(GREEN "OK" RESET "\n");
}
END_TEST

START_TEST(test_s21_strrchr) {
  print_test_header("s21_strrchr",
                    "Locates the last occurrence of a character in string.");
  printf("  - Command: `s21_strrchr(\"Hello\", 'l')`: ");
  ck_assert_ptr_eq(s21_strrchr("Hello", 'l'), strrchr("Hello", 'l'));
  printf(GREEN "OK" RESET "\n");
}
END_TEST

START_TEST(test_s21_strstr) {
  print_test_header("s21_strstr", "Finds the first occurrence of a substring.");
  printf("  - Command: `s21_strstr(\"Hello World\", \"World\")`: ");
  ck_assert_ptr_eq(s21_strstr("Hello World", "World"),
                   strstr("Hello World", "World"));
  printf(GREEN "OK" RESET "\n");
}
END_TEST

START_TEST(test_s21_strerror) {
  print_test_header("s21_strerror",
                    "Returns error message string for error number.");
  printf("  - Command: `s21_strerror(0)`: ");
  ck_assert_str_eq(s21_strerror(0), strerror(0));
  printf(GREEN "OK" RESET "\n");

  printf("  - Command: `s21_strerror(1)`: ");
  ck_assert_str_eq(s21_strerror(1), strerror(1));
  printf(GREEN "OK" RESET "\n");

  printf("  - Command: `s21_strerror(22)`: ");
  ck_assert_str_eq(s21_strerror(22), strerror(22));
  printf(GREEN "OK" RESET "\n");

  printf("  - Command: `s21_strerror(999)`: ");
  char *s21_err = s21_strerror(999);
  char *std_err = strerror(999);
  ck_assert_str_eq(s21_err, std_err);
  printf(GREEN "OK" RESET "\n");
}
END_TEST

START_TEST(test_s21_strtok) {
  print_test_header("s21_strtok",
                    "Splits string into tokens based on delimiters.");
  char s1[30] = "Hello,World,!", s2[30] = "Hello,World,!";
  printf("  - Command: `s21_strtok(s1, \",\")`: ");
  ck_assert_str_eq(s21_strtok(s1, ","), strtok(s2, ","));
  printf(GREEN "OK" RESET "\n");
}
END_TEST

START_TEST(test_s21_sprintf) {
  print_test_header("s21_sprintf", "Sends formatted output to a string.");
  char b1[100], b2[100];
  int n1, n2;
  printf(
      "  - Command: `s21_sprintf(buf, \"%%d %%f %%s\", 123, 1.23, "
      "\"hello\")`: ");
  s21_sprintf(b1, "%d %f %s %n", 123, 1.23, "hello", &n1);
  sprintf(b2, "%d %f %s %n", 123, 1.23, "hello", &n2);
  ck_assert_str_eq(b1, b2);
  printf(GREEN "OK" RESET "\n");
}
END_TEST

START_TEST(test_s21_sprintf_ext) {
  char b1[200], b2[200];
  s21_sprintf(b1, "%+d", 42);
  sprintf(b2, "%+d", 42);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "% d", 42);
  sprintf(b2, "% d", 42);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%-10d", 42);
  sprintf(b2, "%-10d", 42);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%010d", 42);
  sprintf(b2, "%010d", 42);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%#x", 255);
  sprintf(b2, "%#x", 255);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%#X", 255);
  sprintf(b2, "%#X", 255);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%#o", 64);
  sprintf(b2, "%#o", 64);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%5.2f", 3.14159);
  sprintf(b2, "%5.2f", 3.14159);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%.0f", 3.5);
  sprintf(b2, "%.0f", 3.5);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%hd", (short)123);
  sprintf(b2, "%hd", (short)123);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%ld", 123456789L);
  sprintf(b2, "%ld", 123456789L);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%u", 42u);
  sprintf(b2, "%u", 42u);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%x", 255);
  sprintf(b2, "%x", 255);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%o", 64);
  sprintf(b2, "%o", 64);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%c", 'A');
  sprintf(b2, "%c", 'A');
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%%");
  sprintf(b2, "%%");
  ck_assert_str_eq(b1, b2);
  int ptr_val = 42;
  s21_sprintf(b1, "%p", (void *)&ptr_val);
  sprintf(b2, "%p", (void *)&ptr_val);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%i", -123);
  sprintf(b2, "%i", -123);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%.5d", 42);
  sprintf(b2, "%.5d", 42);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%10s", "test");
  sprintf(b2, "%10s", "test");
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%-10s", "test");
  sprintf(b2, "%-10s", "test");
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%.3s", "hello");
  sprintf(b2, "%.3s", "hello");
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%+010d", 123);
  sprintf(b2, "%+010d", 123);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "% 010d", 123);
  sprintf(b2, "% 010d", 123);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%e", 1234.5);
  sprintf(b2, "%e", 1234.5);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%E", 1234.5);
  sprintf(b2, "%E", 1234.5);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%.2e", 0.00123);
  sprintf(b2, "%.2e", 0.00123);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%g", 1234.5);
  sprintf(b2, "%g", 1234.5);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%G", 0.000123);
  sprintf(b2, "%G", 0.000123);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%g", 0.00001);
  sprintf(b2, "%g", 0.00001);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%g", 1000000.0);
  sprintf(b2, "%g", 1000000.0);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%+e", -123.45);
  sprintf(b2, "%+e", -123.45);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "% e", 123.45);
  sprintf(b2, "% e", 123.45);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%15.5e", 123.45);
  sprintf(b2, "%15.5e", 123.45);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%-15.5e", 123.45);
  sprintf(b2, "%-15.5e", 123.45);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%#g", 123.0);
  sprintf(b2, "%#g", 123.0);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%0d %0u %0x", 0, 0u, 0);
  sprintf(b2, "%0d %0u %0x", 0, 0u, 0);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%-5c", 'x');
  sprintf(b2, "%-5c", 'x');
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%#o", 0);
  sprintf(b2, "%#o", 0);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%#x", 0);
  sprintf(b2, "%#x", 0);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%.0d", 0);
  sprintf(b2, "%.0d", 0);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%5.3d", 42);
  sprintf(b2, "%5.3d", 42);
  ck_assert_str_eq(b1, b2);
  s21_sprintf(b1, "%+d %+f", 42, 3.14);
  sprintf(b2, "%+d %+f", 42, 3.14);
  ck_assert_str_eq(b1, b2);
}
END_TEST

START_TEST(test_s21_sscanf) {
  print_test_header("s21_sscanf", "Reads formatted input from a string.");
  int a1, a2;
  float f1, f2;
  char s1[10], s2[10];
  printf(
      "  - Command: `s21_sscanf(\"123 1.23 hello\", \"%%d %%f %%s\", &a, &f, "
      "s)`: ");
  s21_sscanf("123 1.23 hello", "%d %f %s", &a1, &f1, s1);
  sscanf("123 1.23 hello", "%d %f %s", &a2, &f2, s2);
  ck_assert_int_eq(a1, a2);
  ck_assert_float_eq(f1, f2);
  printf(GREEN "OK" RESET "\n");
}
END_TEST

START_TEST(test_s21_sscanf_ext) {
  int i1, i2;
  unsigned u1, u2;
  short h1, h2;
  long l1, l2;
  float f1, f2;
  char c1, c2;
  char s1[50], s2[50];
  s21_sscanf("42", "%d", &i1);
  sscanf("42", "%d", &i2);
  ck_assert_int_eq(i1, i2);
  s21_sscanf("-123", "%i", &i1);
  sscanf("-123", "%i", &i2);
  ck_assert_int_eq(i1, i2);
  s21_sscanf("0x1A", "%i", &i1);
  sscanf("0x1A", "%i", &i2);
  ck_assert_int_eq(i1, i2);
  s21_sscanf("077", "%i", &i1);
  sscanf("077", "%i", &i2);
  ck_assert_int_eq(i1, i2);
  s21_sscanf("255", "%u", &u1);
  sscanf("255", "%u", &u2);
  ck_assert_int_eq(u1, u2);
  s21_sscanf("ff", "%x", &u1);
  sscanf("ff", "%x", &u2);
  ck_assert_int_eq(u1, u2);
  s21_sscanf("100", "%o", &u1);
  sscanf("100", "%o", &u2);
  ck_assert_int_eq(u1, u2);
  s21_sscanf("123", "%hd", &h1);
  sscanf("123", "%hd", &h2);
  ck_assert_int_eq(h1, h2);
  s21_sscanf("123456", "%ld", &l1);
  sscanf("123456", "%ld", &l2);
  ck_assert_int_eq(l1, l2);
  s21_sscanf("3.14", "%f", &f1);
  sscanf("3.14", "%f", &f2);
  ck_assert_float_eq(f1, f2);
  /* exponent: e/E, +/-, same as s21_strtold */
  s21_sscanf("1.5e2", "%f", &f1);
  sscanf("1.5e2", "%f", &f2);
  ck_assert_float_eq(f1, f2);
  s21_sscanf("1.5E-2", "%f", &f1);
  sscanf("1.5E-2", "%f", &f2);
  ck_assert_float_eq(f1, f2);
  s21_sscanf("2.5e+3", "%e", &f1);
  sscanf("2.5e+3", "%e", &f2);
  ck_assert_float_eq(f1, f2);
  s21_sscanf("9.9E-1", "%E", &f1);
  sscanf("9.9E-1", "%E", &f2);
  ck_assert_float_eq(f1, f2);
  s21_sscanf("A", "%c", &c1);
  sscanf("A", "%c", &c2);
  ck_assert_int_eq(c1, c2);
  s21_sscanf("hello", "%s", s1);
  sscanf("hello", "%s", s2);
  ck_assert_str_eq(s1, s2);
  int n1, n2;
  s21_sscanf("test", "test%n", &n1);
  sscanf("test", "test%n", &n2);
  ck_assert_int_eq(n1, n2);
  s21_sscanf("123 456", "%d %*d", &i1);
  sscanf("123 456", "%d %*d", &i2);
  ck_assert_int_eq(i1, i2);
}
END_TEST

START_TEST(test_s21_to_upper) {
  print_test_header("s21_to_upper",
                    "Returns a copy of the string converted to uppercase.");
  char *res = (char *)s21_to_upper("hello");
  printf("  - Command: `s21_to_upper(\"hello\")` -> \"%s\": ", res);
  ck_assert_str_eq(res, "HELLO");
  free(res);
  printf(GREEN "OK" RESET "\n");
}
END_TEST

START_TEST(test_s21_to_lower) {
  print_test_header("s21_to_lower",
                    "Returns a copy of the string converted to lowercase.");
  char *res = (char *)s21_to_lower("HELLO");
  printf("  - Command: `s21_to_lower(\"HELLO\")` -> \"%s\": ", res);
  ck_assert_str_eq(res, "hello");
  free(res);
  printf(GREEN "OK" RESET "\n");
}
END_TEST

START_TEST(test_s21_insert) {
  print_test_header("s21_insert",
                    "Inserts one string into another at a specific index.");
  char *res = (char *)s21_insert("Hello!", " World", 5);
  printf("  - Command: `s21_insert(\"Hello!\", \" World\", 5)` -> \"%s\": ",
         res);
  ck_assert_str_eq(res, "Hello World!");
  free(res);
  printf(GREEN "OK" RESET "\n");
}
END_TEST

START_TEST(test_s21_trim) {
  print_test_header("s21_trim",
                    "Removes leading/trailing characters from string.");
  char *res = (char *)s21_trim("  hello  ", " ");
  printf("  - Command: `s21_trim(\"  hello  \", \" \")` -> \"%s\": ", res);
  ck_assert_str_eq(res, "hello");
  free(res);
  printf(GREEN "OK" RESET "\n");
}
END_TEST

Suite *s21_string_suite(void) {
  Suite *s = suite_create("s21_string");
  TCase *tc = tcase_create("Core");
  tcase_add_test(tc, test_s21_strlen);
  tcase_add_test(tc, test_s21_memchr);
  tcase_add_test(tc, test_s21_memcmp);
  tcase_add_test(tc, test_s21_memcpy);
  tcase_add_test(tc, test_s21_memset);
  tcase_add_test(tc, test_s21_strncat);
  tcase_add_test(tc, test_s21_strchr);
  tcase_add_test(tc, test_s21_strncmp);
  tcase_add_test(tc, test_s21_strncpy);
  tcase_add_test(tc, test_s21_strcspn);
  tcase_add_test(tc, test_s21_strerror);
  tcase_add_test(tc, test_s21_strpbrk);
  tcase_add_test(tc, test_s21_strrchr);
  tcase_add_test(tc, test_s21_strstr);
  tcase_add_test(tc, test_s21_strtok);
  tcase_add_test(tc, test_s21_sprintf);
  tcase_add_test(tc, test_s21_sprintf_ext);
  tcase_add_test(tc, test_s21_sscanf);
  tcase_add_test(tc, test_s21_sscanf_ext);
  tcase_add_test(tc, test_s21_to_upper);
  tcase_add_test(tc, test_s21_to_lower);
  tcase_add_test(tc, test_s21_insert);
  tcase_add_test(tc, test_s21_trim);
  suite_add_tcase(s, tc);
  return s;
}

int main(void) {
  printf("\n" YELLOW "=== RUNNING S21_STRING TESTS ===" RESET "\n");
  Suite *s = s21_string_suite();
  SRunner *sr = srunner_create(s);
  srunner_run_all(sr, CK_NORMAL);
  int number_failed = srunner_ntests_failed(sr);
  srunner_free(sr);
  return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
