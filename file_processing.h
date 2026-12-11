#ifndef FILE_PROCESSING_H
#define FILE_PROCESSING_H
#include <stdio.h>

#define DEFAULT_FILE "input.txt"
#define NOT_IMPLEMENTED (-1)

/* Результат read_line: 1 - строка прочитана, 0 - конец файла,
   -1 - строка слишком длинная, -2 - ошибка чтения. */
int read_line(FILE *stream, char *line, int size);

/* Результат read_x: 1 - число прочитано, 0 - конец ввода,
   -1 - введено не число, -2 - ошибка чтения. Ничего не выводит. */
int read_x(FILE *stream, double *x);

/* Заглушки для следующих этапов. Пока всегда возвращают NOT_IMPLEMENTED. */
int process_stream(const char *filename);
int calculate_statistics(void);

#endif
