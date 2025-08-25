#include "s21_cat.h"

#include "../common/utils.h"

void parse_cat_flags(int argc, char *argv[], cat_flags *flags,
                     int *file_index) {
  for (int i = 1; i < argc; i++) {
    if (argv[i][0] == '-') {
      if (strchr(argv[i], 'b')) flags->b = true;
      if (strchr(argv[i], 'e')) flags->e = true;
      if (strchr(argv[i], 'n')) flags->n = true;
      if (strchr(argv[i], 's')) flags->s = true;
      if (strchr(argv[i], 't')) flags->t = true;
    } else {
      *file_index = i;
      break;
    }
  }
}

void cat_file(const char *filename, cat_flags flags) {
  FILE *fp = fopen(filename, "r");
  if (!fp) {
    print_error("cannot open file");
    return;
  }

  int c, prev = '\n';
  int line_num = 1;
  int empty_count = 0;

  while ((c = fgetc(fp)) != EOF) {
    // Сжатие пустых строк (-s)
    if (flags.s && c == '\n' && prev == '\n') {
      empty_count++;
      if (empty_count > 1) {
        prev = c;
        continue;
      }
    } else {
      empty_count = 0;
    }

    // Нумерация строк
    if (prev == '\n') {
      if (flags.b && c != '\n') {
        printf("%6d\t", line_num++);
      } else if (flags.n && !flags.b) {
        printf("%6d\t", line_num++);
      }
    }

    // Отображение символов
    if (c == '\t' && flags.t) {
      printf("^I");
    } else if (c == '\n' && flags.e) {
      printf("$\n");
    } else {
      putchar(c);
    }

    prev = c;
  }

  fclose(fp);
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    print_error("no input files");
    return 1;
  }

  cat_flags flags = {0};
  int file_index = 1;
  parse_cat_flags(argc, argv, &flags, &file_index);

  for (int i = file_index; i < argc; i++) {
    cat_file(argv[i], flags);
  }

  return 0;
}
