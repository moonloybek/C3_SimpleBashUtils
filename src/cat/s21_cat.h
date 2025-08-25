#ifndef SRC_CAT_S21_CAT_H_
#define SRC_CAT_S21_CAT_H_

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  bool b;  
  bool e; 
  bool n; 
  bool s; 
  bool t; 
} cat_flags;

// Парсинг аргументов командной строки
void parse_cat_flags(int argc, char **argv, cat_flags *flags, int *file_index);

// Вывод содержимого файла с учётом флагов
void cat_file(const char *filename, cat_flags flags);

#endif  // SRC_CAT_S21_CAT_H_
