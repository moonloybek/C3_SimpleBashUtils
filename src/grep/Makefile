CC=gcc
CFLAGS=-Wall -Wextra -Werror -std=c11

s21_grep: s21_grep.c ../common/utils.c
	$(CC) $(CFLAGS) s21_grep.c ../common/utils.c -o s21_grep

clean:
	rm -f s21_grep
