#ifndef S21_GREP_H
#define S21_GREP_H

#include <regex.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  bool i;
  bool v;
  bool c;
  bool l;
  bool n;
  bool h;
  bool s;
  bool f;
  bool o;
  char pattern[256];
} grep_flags;

void parse_grep_flags(int argc, char *argv[], grep_flags *flags,
                      int *file_index);
void grep_file(const char *filename, grep_flags flags, int multiple_files);
void print_match_only(const char *line, regex_t *regex, int line_num,
                      const char *filename, grep_flags flags,
                      int multiple_files);

#endif