#include <locale.h>
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_LINE_LENGTH 1024
#define MAX_PATTERNS 100

void print_usage();
int compile_regex(regex_t *regex, const char *pattern, int ignore_case);
int process_file(const char *filename, regex_t *regexes, int pattern_count,
                 int invert_match, int count_only, int list_files,
                 int print_line_number, int suppress_errors, int only_matching,
                 int suppress_file_names);
int load_patterns_from_file(const char *filename, char *patterns[],
                            int *pattern_count);
void process_line(const char *line, int line_number, regex_t *regexes,
                  int print_line_number, int only_matching,
                  const char *filename, int suppress_file_names);

int main(int argc, char *argv[]) {
  setlocale(LC_ALL, "");
  if (argc < 3) {
    print_usage();
    return 1;
  }

  int ignore_case = 0, invert_match = 0, count_only = 0, list_files = 0,
      print_line_number = 0, suppress_file_names = 0;
  int suppress_errors = 0, only_matching = 0;
  char *patterns[MAX_PATTERNS];
  int pattern_count = 0;
  int opt;

  while ((opt = getopt(argc, argv, "e:ivclnhsfo")) != -1) {
    switch (opt) {
      case 'e':
        patterns[pattern_count++] = optarg;
        break;
      case 'i':
        ignore_case = 1;
        break;
      case 'v':
        invert_match = 1;
        break;
      case 'c':
        count_only = 1;
        break;
      case 'l':
        list_files = 1;
        break;
      case 'n':
        print_line_number = 1;
        break;
      case 'h':
        suppress_file_names = 1;
        break;
      case 's':
        suppress_errors = 1;
        break;
      case 'f':
        if (optind < argc) {
          if (load_patterns_from_file(argv[optind], patterns, &pattern_count) !=
              0) {
            return 1;
          }
          optind++;
        } else {
          print_usage();
          return 1;
        }
        break;
      case 'o':
        only_matching = 1;
        break;
      default:
        print_usage();
        return 1;
    }
  }

  if (pattern_count == 0) {
    patterns[pattern_count++] = argv[optind++];
  }

  regex_t regexes[MAX_PATTERNS];
  for (int i = 0; i < pattern_count; i++) {
    if (compile_regex(&regexes[i], patterns[i], ignore_case) != 0) {
      fprintf(stderr, "Could not compile regex: %s\n", patterns[i]);
      return 1;
    }
  }

  int multiple_files = (argc - optind > 1);

  for (int i = optind; i < argc; i++) {
    if (process_file(argv[i], regexes, pattern_count, invert_match, count_only,
                     list_files, print_line_number, suppress_errors,
                     only_matching,
                     suppress_file_names || !multiple_files) == 1) {
      for (int k = 0; k < pattern_count; k++) {
        regfree(&regexes[k]);
      }
      return 1;
    }
  }

  for (int i = 0; i < pattern_count; i++) {
    regfree(&regexes[i]);
  }
  return 0;
}

void print_usage() {
  printf("Usage: s21_grep [OPTIONS] PATTERN [FILE...]\n");
  printf("Options:\n");
  printf("  -e PATTERN  Use PATTERN as the pattern.\n");
  printf("  -i          Ignore case distinctions.\n");
  printf("  -v          Select non-matching lines.\n");
  printf("  -c          Print only a count of matching lines per FILE.\n");
  printf("  -l          Print only names of FILEs with matching lines.\n");
  printf("  -n          Print line number with output lines.\n");
  printf("  -h          Suppress the prefixing of file names on output.\n");
  printf("  -s          Suppress error messages.\n");
  printf("  -f FILE     Obtain pattern from FILE.\n");
  printf("  -o          Print only the matching part of the line.\n");
}

int compile_regex(regex_t *regex, const char *pattern, int ignore_case) {
  int regex_flags = REG_EXTENDED;
  if (ignore_case) {
    regex_flags |= REG_ICASE;
  }
  return regcomp(regex, pattern, regex_flags);
}

int process_file(const char *filename, regex_t *regexes, int pattern_count,
                 int invert_match, int count_only, int list_files,
                 int print_line_number, int suppress_errors, int only_matching,
                 int suppress_file_names) {
  FILE *file = fopen(filename, "r");
  if (!file) {
    if (!suppress_errors) {
      perror("fopen");
    }
    return 1;
  }

  char line[MAX_LINE_LENGTH];
  int line_number = 0;
  int match_count = 0;

  while (fgets(line, sizeof(line), file)) {
    line_number++;
    int match = 0;
    for (int i = 0; i < pattern_count; i++) {
      if (regexec(&regexes[i], line, 0, NULL, 0) == 0) {
        match = 1;
        break;
      }
    }
    if (invert_match) {
      match = !match;
    }

    if (match) {
      match_count++;
      if (!count_only && !list_files) {
        process_line(line, line_number, regexes, print_line_number,
                     only_matching, filename, suppress_file_names);
      }
    }
  }

  if (count_only) {
    printf("%d\n", match_count);
  }

  if (list_files && match_count > 0) {
    printf("%s\n", filename);
  }

  fclose(file);
  return match_count > 0 ? 0 : 1;
}

void process_line(const char *line, int line_number, regex_t *regexes,
                  int print_line_number, int only_matching,
                  const char *filename, int suppress_file_names) {
  if (only_matching) {
    regmatch_t pmatch[1];
    char *cursor = (char *)line;
    while (regexec(&regexes[0], cursor, 1, pmatch, 0) == 0) {
      if (!suppress_file_names) {
        printf("%s:", filename);
      }
      printf("%.*s\n", (int)(pmatch[0].rm_eo - pmatch[0].rm_so),
             cursor + pmatch[0].rm_so);
      cursor += pmatch[0].rm_eo;
    }
  } else {
    if (print_line_number) {
      if (!suppress_file_names) {
        printf("%s:", filename);
      }
      printf("%d:%s", line_number, line);
    } else {
      if (!suppress_file_names) {
        printf("%s:", filename);
      }
      printf("%s", line);
    }
  }
}

int load_patterns_from_file(const char *filename, char *patterns[],
                            int *pattern_count) {
  FILE *pattern_file = fopen(filename, "r");
  if (!pattern_file) {
    perror("fopen");
    return 1;
  }
  static char pattern_buffer[MAX_LINE_LENGTH];
  while (fgets(pattern_buffer, sizeof(pattern_buffer), pattern_file) != NULL) {
    pattern_buffer[strcspn(pattern_buffer, "\n")] = '\0';
    patterns[(*pattern_count)++] = strdup(pattern_buffer);
    if (*pattern_count >= MAX_PATTERNS) {
      fprintf(stderr, "Too many patterns\n");
      fclose(pattern_file);
      return 1;
    }
  }
  fclose(pattern_file);
  return 0;
}