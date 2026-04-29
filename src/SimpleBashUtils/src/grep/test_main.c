#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *run_command(const char *command) {
  FILE *fp;
  char *result = NULL;
  size_t size = 0;

  fp = popen(command, "r");
  if (fp == NULL) {
    perror("popen");
    exit(EXIT_FAILURE);
  }

  while (!feof(fp)) {
    char buffer[128];
    if (fgets(buffer, sizeof(buffer), fp) != NULL) {
      size_t len = strlen(buffer);
      result = realloc(result, size + len + 1);
      strcpy(result + size, buffer);
      size += len;
    }
  }

  pclose(fp);
  return result;
}

void test_grep(const char *options, const char *text, const char *filename) {
  char command[256];
  char *output_s21_grep;
  char *output_grep;
  int code = 0;

  snprintf(command, sizeof(command), "./s21_grep %s %s %s", options, text,
           filename);
  output_s21_grep = run_command(command);

  snprintf(command, sizeof(command), "grep %s %s %s", options, text, filename);
  output_grep = run_command(command);

  if (output_s21_grep == NULL && output_grep == NULL) {
    printf("Test passed for options: %s\n", options);
  } else if (output_s21_grep == NULL || output_grep == NULL) {
    printf("Test failed for options: %s | ", options);
    printf("One of the outputs is NULL.\n");
    code = 1;
  } else if (strcmp(output_s21_grep, output_grep) == 0) {
    printf("Test passed for options: %s\n", options);
  } else {
    printf("Test failed for options: %s\n", options);
    printf("s21_grep output:\n%s\n", output_s21_grep);
    printf("grep output:\n%s\n", output_grep);
    code = 1;
  }

  free(output_s21_grep);
  free(output_grep);
  if (code != 0) exit(code);
}

int main() {
  FILE *file = fopen("test.txt", "w");
  if (!file) {
    perror("fopen");
    return 1;
  }
  fprintf(file,
          "Это простой текстовый файл.\n"
          "Он содержит несколько строк.\n"
          "Цель этого файла - протестировать утилиту grep.\n"
          "Посмотрим, сможет ли grep найти слово 'тест'.\n"
          "Еще одна строка со словом тест.\n\n"
          "И еще одна строка без ключевого слова.\n");
  fclose(file);

  test_grep("", "и", "test.txt");
  test_grep("", "asd", "test.txt");
  test_grep("-e", "и", "test.txt");
  test_grep("-i", "и", "test.txt");
  test_grep("-v", "и", "test.txt");
  test_grep("-c", "и", "test.txt");
  test_grep("-l", "и", "test.txt");
  test_grep("-n", "и", "test.txt");
  test_grep("-h", "и", "test.txt");
  test_grep("-s", "и", "test.txt");
  test_grep("-f", "patterns.txt", "test.txt");
  test_grep("-o", "и", "test.txt");
  test_grep("-o", "тест", "test.txt");
  test_grep("-iv", "и", "test.txt");
  test_grep("-in", "и", "test.txt");
  test_grep("-ic", "и", "test.txt");
  test_grep("-il", "и", "test.txt");
  test_grep("-ih", "и", "test.txt");
  test_grep("-is", "и", "test.txt");
  test_grep("-io", "и", "test.txt");
  test_grep("-io", "тест", "test.txt");
  test_grep("-if", "patterns.txt", "test.txt");
  test_grep("-vc", "и", "test.txt");
  test_grep("-vl", "и", "test.txt");
  test_grep("-vn", "и", "test.txt");
  test_grep("-vh", "и", "test.txt");
  test_grep("-vc", "и", "test.txt");
  test_grep("-inv", "и", "test.txt");

  remove("test.txt");
  return 0;
}