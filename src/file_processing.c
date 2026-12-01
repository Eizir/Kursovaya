#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "file_processing.h"
#include "calculations.h"

int read_number(const char *prompt, double *value)
{
    char line[256];
    char *end;

    printf("%s", prompt);
    if (!fgets(line, sizeof line, stdin))
        return 0;

    *value = strtod(line, &end);
    if (end == line || (*end && *end != '\n' && *end != '\r') || !isfinite(*value))
        return 0;
    return 1;
}

int read_x(double *x)
{
    char line[256];
    char *end;
    double v;

    while (1) {
        printf("Введите X (X > %.0f): ", X_MIN);
        if (!fgets(line, sizeof line, stdin))
            return 0;

        v = strtod(line, &end);
        if (end == line || (*end && *end != '\n' && *end != '\r')) {
            puts("Ошибка: нужно ввести число.");
            continue;
        }
        if (!isfinite(v) || v <= X_MIN) {
            printf("Недопустимое X: по условию X должен быть строго больше %.0f.\n", X_MIN);
            continue;
        }
        *x = v;
        return 1;
    }
}

void stats_init(Statistics *st)
{
    st->min = st->max = st->last = st->sum = st->mean = 0.0;
    st->count = 0;
}

void stats_add(Statistics *st, double q)
{
    if (st->count == 0)
        st->min = st->max = q;
    if (q < st->min)
        st->min = q;
    if (q > st->max)
        st->max = q;
    st->last = q;
    st->sum += q;
    st->count++;
    st->mean = st->sum / (double)st->count;
}

void stats_print(const char *title, const Statistics *st)
{
    printf("%s\n", title);
    if (st->count == 0) {
        puts("  нет измерений в заданном интервале.");
        return;
    }
    printf("  количество = %zu, min = %.4f, max = %.4f, среднее = %.4f, последнее = %.4f\n",
           st->count, st->min, st->max, st->mean, st->last);
}

void print_measurement(double x, double q, State s)
{
    printf("X = %.4f | Q = %.4f | STATE = %s (код %d)\n",
           x, q, state_name(s), (int)s);
}

int process_stream(const char *filename, double q_low, double q_high, size_t fifo_window)
{
    FILE *f;
    Statistics all, in_range;
    size_t line_no = 0, accepted = 0, rejected = 0;
    double fifo[MAX_WINDOW];
    size_t fifo_count = 0, fifo_pos = 0;
    double fifo_sum = 0.0;
    char line[256];
    char *p, *end;
    double value, q;
    State s;

    f = fopen(filename, "r");
    if (!f) {
        perror("Не удалось открыть входной файл");
        return 0;
    }

    stats_init(&all);
    stats_init(&in_range);

    printf("\nФайл: %s | интервал Q = [%.4f; %.4f]\n", filename, q_low, q_high);

    while (fgets(line, sizeof line, f)) {
        line_no++;
        p = line;
        while (*p == ' ' || *p == '\t')
            p++;
        if (*p == '\0' || *p == '\n' || *p == '#')
            continue;

        value = strtod(p, &end);
        if (end == p ||
            (*end && *end != '\n' && *end != '\r' && *end != ' ' && *end != '\t') ||
            !validate_x(value)) {
            printf("Строка %zu пропущена: некорректная запись или X <= %.0f.\n",
                   line_no, X_MIN);
            rejected++;
            continue;
        }

        if (compute_q(value, &q) != 0) {
            printf("Строка %zu пропущена: ошибка вычисления Q.\n", line_no);
            rejected++;
            continue;
        }

        s = control(q);
        accepted++;
        print_measurement(value, q, s);
        stats_add(&all, q);

        if (q >= q_low && q <= q_high)
            stats_add(&in_range, q);

        if (fifo_window > 0) {
            if (fifo_count < fifo_window) {
                fifo[fifo_count++] = q;
                fifo_sum += q;
            } else {
                fifo_sum -= fifo[fifo_pos];
                fifo[fifo_pos] = q;
                fifo_sum += q;
                fifo_pos = (fifo_pos + 1) % fifo_window;
            }
            printf("  FIFO(%zu): среднее Q окна = %.4f\n",
                   fifo_count, fifo_sum / (double)fifo_count);
        }
    }

    if (ferror(f))
        puts("Предупреждение: ошибка чтения файла.");
    fclose(f);

    puts("\n--- Итог ---");
    printf("Обработано корректных: %zu; пропущено: %zu\n", accepted, rejected);
    stats_print("Статистика всех измерений:", &all);
    stats_print("Статистика Q в заданном интервале:", &in_range);

    return 1;
}
