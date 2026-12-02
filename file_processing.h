#ifndef FILE_PROCESSING_H
#define FILE_PROCESSING_H
#include <stdio.h>
#include <stddef.h>
#include "calculations.h"
#define DEFAULT_FILE "input.txt"
#define MEASUREMENT_COUNT 40
#define STAT_FIRST 1
#define STAT_LAST 21
#define STAT_MID 10

/* 1 — строка прочитана, 0 — EOF, -1 — слишком длинная, -2 — ошибка чтения. */
int read_line(FILE *stream, char *line, int size);
int read_x(double *x);
void print_measurement(double x, double q, State s);
int calculate_statistics(const double q[], const int valid[], size_t count,
                         double *mean1, double *mean2, double *difference);
int process_stream(const char *filename);
#endif
