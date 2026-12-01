#ifndef FILE_PROCESSING_H
#define FILE_PROCESSING_H

#include <stddef.h>
#include "calculations.h"

#define MAX_WINDOW 1000
#define DEFAULT_FILE "input.txt"

typedef struct {
    double min;
    double max;
    double sum;
    double mean;
    double last;
    size_t count;
} Statistics;

/* Чтение одного числа с консоли с повторным запросом при ошибке */
int read_number(const char *prompt, double *value);

/* Чтение X с проверкой X > 53 */
int read_x(double *x);

/* Инициализация и обновление статистики */
void stats_init(Statistics *st);
void stats_add(Statistics *st, double q);
void stats_print(const char *title, const Statistics *st);

/* Вывод результата одного измерения */
void print_measurement(double x, double q, State s);

/* Потоковая обработка файла + статистика + FIFO */
int process_stream(const char *filename, double q_low, double q_high, size_t fifo_window);

#endif
