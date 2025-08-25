#ifndef S21_GREP_H
#define S21_GREP_H

#include <regex.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  bool i;             // ignore case
  bool v;             // invert match
  bool c;             // count matches
  bool l;             // list matching files
  bool n;             // show line numbers
  bool h;             // no filename prefix
  bool s;             // suppress errors
  bool f;             // patterns from file
  bool o;             // show only match
  char pattern[256];  // строка-шаблон
} grep_flags;

void parse_grep_flags(int argc, char *argv[], grep_flags *flags,
                      int *file_index);
void grep_file(const char *filename, grep_flags flags, int multiple_files);
void print_match_only(const char *line, regex_t *regex, int line_num,
                      const char *filename, grep_flags flags,
                      int multiple_files);

#endif