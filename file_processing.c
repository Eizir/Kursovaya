#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <errno.h>
#include "file_processing.h"

int read_line(FILE *stream, char *line, int size)
{
    int c;
    if (!fgets(line, size, stream))
        return ferror(stream) ? -2 : 0;
    if (strchr(line, '\n') == NULL && !feof(stream)) {
        c = fgetc(stream);
        if (c != '\n' && c != EOF) {
            while ((c = fgetc(stream)) != '\n' && c != EOF) { }
            return ferror(stream) ? -2 : -1;
        }
        if (ferror(stream)) return -2;
    }
    line[strcspn(line, "\r\n")] = '\0';
    return 1;
}

/* Допускается одна десятичная точка или запятая; посторонние символы запрещены. */
static int parse_number(char *line, double *value)
{
    char *end;
    char *comma = strchr(line, ',');
    if (comma != NULL) {
        if (strchr(comma + 1, ',') || strchr(line, '.')) return 0;
        *comma = '.';
    }
    errno = 0;
    *value = strtod(line, &end);
    if (end == line || errno == ERANGE || !isfinite(*value)) return 0;
    while (isspace((unsigned char)*end)) ++end;
    return *end == '\0';
}

int read_x(double *x)
{
    char line[256];
    int status;
    for (;;) {
        printf("Введите X (уровень заполнения, %%): ");
        status = read_line(stdin, line, sizeof line);
        if (status == 0 || status == -2) return 0;
        if (status == -1 || !parse_number(line, x)) {
            puts("Ошибка: введите одно конечное число.");
            continue;
        }
        if (!validate_x(*x)) {
            printf("Ошибка: %s.\n", x_error(*x));
            continue;
        }
        return 1;
    }
}

void print_measurement(double x, double q, State s)
{
    printf("X = %.4f %% | Q = %.4f | STATE = %s (код %d) | X: %s\n",
           x, q, state_name(s), (int)s,
           x >= X_BOUND_1 && x <= X_BOUND_2 ? "штатный режим" : "отклонение");
}

/* Номера в задании начинаются с 1; индексы массива C — с 0. */
int calculate_statistics(const double q[], const int valid[], size_t count,
                         double *mean1, double *mean2, double *difference)
{
    double sum1 = 0.0, sum2 = 0.0;
    size_t i;
    if (count < STAT_LAST) return 0;
    for (i = STAT_FIRST - 1; i < STAT_LAST; ++i) {
        if (!valid[i]) return 0;
        if (i < STAT_MID) sum1 += q[i];
        else sum2 += q[i];
    }
    *mean1 = sum1 / (STAT_MID - STAT_FIRST + 1);
    *mean2 = sum2 / (STAT_LAST - STAT_MID);
    *difference = *mean2 - *mean1;
    return 1;
}

int process_stream(const char *filename)
{
    FILE *f = fopen(filename, "r");
    char line[256], *p;
    double x, value, q[MEASUREMENT_COUNT] = {0};
    int valid[MEASUREMENT_COUNT] = {0};
    double mean1, mean2, difference;
    size_t line_no = 0, count = 0, accepted = 0, rejected = 0;
    int status;
    if (!f) {
        printf("Ошибка открытия файла: %s\n", filename);
        return 0;
    }
    printf("\nФайл: %s | LCL = %.2f\n", filename, Q_LOW);
    while ((status = read_line(f, line, sizeof line)) != 0) {
        if (status == -2) break;
        ++line_no;
        p = line;
        /* Пустые строки и комментарии не являются измерениями. */
        if (status == 1) {
            if (line_no == 1 && (unsigned char)p[0] == 0xEF &&
                (unsigned char)p[1] == 0xBB && (unsigned char)p[2] == 0xBF) p += 3;
            while (isspace((unsigned char)*p)) ++p;
            if (*p == '\0' || *p == '#') continue;
        }
        ++count;
        if (status == -1 || !parse_number(p, &x)) {
            printf("Измерение %zu (строка %zu): некорректная запись.\n", count, line_no);
            ++rejected;
            continue;
        }
        if (compute_q(x, &value) != 0) {
            printf("Измерение %zu (строка %zu): %s.\n", count, line_no, x_error(x));
            ++rejected;
            continue;
        }
        if (count <= MEASUREMENT_COUNT) {
            q[count - 1] = value;
            valid[count - 1] = 1;
        }
        ++accepted;
        printf("%zu. ", count);
        print_measurement(x, value, control(value));
    }
    fclose(f);
    if (status == -2) {
        puts("Ошибка чтения файла: статистика не рассчитана.");
        return 0;
    }
    printf("\nЗаписей: %zu; корректных: %zu; ошибочных: %zu\n", count, accepted, rejected);
    if (count == 0) puts("Файл пуст или не содержит измерений.");
    if (count != MEASUREMENT_COUNT)
        printf("Предупреждение: по варианту требуется %d измерений.\n", MEASUREMENT_COUNT);
    if (calculate_statistics(q, valid, count, &mean1, &mean2, &difference)) {
        printf("Среднее Q[1..10] = %.6f\n", mean1);
        printf("Среднее Q[11..21] = %.6f\n", mean2);
        printf("Разность (вторая - первая) = %.6f\n", difference);
    } else {
        puts("Статистика Q[1..21] недоступна: не хватает корректных данных на заданных позициях.");
    }
    return count == MEASUREMENT_COUNT && rejected == 0;
}
