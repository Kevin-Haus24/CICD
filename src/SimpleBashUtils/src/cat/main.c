#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
Usage: s21_cat [OPTION]... [FILE]...
Concatenate FILE(s) to standard output.
-b, --number-nonblank    number nonempty output lines, overrides -n
-e                       equivalent to -vE
-E, --show-ends          display $ at end of each line
-n, --number             number all output lines
-s, --squeeze-blank      suppress repeated empty output lines
-t                       equivalent to -vT
-T, --show-tabs          display TAB characters as ^I
-v, --show-nonprinting   use ^ and M- notation, except for LFD and TAB
*/

void process_file(FILE *file, int number_nonblank, int show_ends, int number,
                  int squeeze_blank, int show_tabs, int show_nonprinting);

int main(int argc, char *argv[]) {
  int number_nonblank = 0, show_ends = 0, number = 0, squeeze_blank = 0,
      show_tabs = 0, show_nonprinting = 0;

  for (int i = 1; i < argc; i++) {
    if (strcmp(argv[i], "-b") == 0 ||
        strcmp(argv[i], "--number-nonblank") == 0) {
      number_nonblank = 1;
    } else if (strcmp(argv[i], "-e") == 0) {
      show_ends = 1;
      show_nonprinting = 1;
    } else if (strcmp(argv[i], "-E") == 0 ||
               strcmp(argv[i], "--show-ends") == 0) {
      show_ends = 1;
    } else if (strcmp(argv[i], "-n") == 0 || strcmp(argv[i], "--number") == 0) {
      number = 1;
    } else if (strcmp(argv[i], "-s") == 0 ||
               strcmp(argv[i], "--squeeze-blank") == 0) {
      squeeze_blank = 1;
    } else if (strcmp(argv[i], "-t") == 0) {
      show_tabs = 1;
      show_nonprinting = 1;
    } else if (strcmp(argv[i], "-T") == 0 ||
               strcmp(argv[i], "--show-tabs") == 0) {
      show_tabs = 1;
    } else if (strcmp(argv[i], "-v") == 0 ||
               strcmp(argv[i], "--show-nonprinting") == 0) {
      show_nonprinting = 1;
    } else {
      FILE *file = fopen(argv[i], "r");
      if (!file) {
        perror("s21_cat");
        return 1;
      }
      process_file(file, number_nonblank, show_ends, number, squeeze_blank,
                   show_tabs, show_nonprinting);
      fclose(file);
    }
  }

  return 0;
}

void process_file(FILE *file, int number_nonblank, int show_ends, int number,
                  int squeeze_blank, int show_tabs, int show_nonprinting) {
  int line_number = 1;
  int empty_line_count = 0;
  char buffer[4096];

  while (fgets(buffer, sizeof(buffer), file)) {
    int is_empty_line = (buffer[0] == '\n');
    if (squeeze_blank && is_empty_line) {
      if (empty_line_count > 0) {
        continue;
      }
      empty_line_count++;
    } else {
      empty_line_count = 0;
    }

    if (number_nonblank && !is_empty_line) {
      printf("%6d\t", line_number++);
    } else if (number) {
      printf("%6d\t", line_number++);
    }

    for (char *p = buffer; *p; p++) {
      if (show_tabs && *p == '\t') {
        printf("^I");
      } else if (show_nonprinting && !isprint(*p) && *p != '\n' && *p != '\t') {
        if (iscntrl(*p)) {
          printf("^%c", *p + 64);
        } else if ((unsigned char)*p >= 128) {
          printf("M-^%c", *p - 128 + 64);
        } else {
          printf("M-%c", *p - 128);
        }
      } else if (*p == '\n') {
        if (show_ends) {
          printf("$\n");
        } else {
          putchar('\n');
        }
      } else {
        putchar(*p);
      }
    }
  }
}