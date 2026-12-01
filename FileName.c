#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>
#include <string.h>

#define MAX_WINDOW 1000

typedef enum { STATE_LOW=0, STATE_NORMAL=1, STATE_HIGH=2, STATE_WARNING=3, STATE_ALARM=4 } State;

typedef struct {
    double min, max, sum, mean;
    double last;
    size_t count;
} Statistics;

static int read_x(double *x) {
    char line[256];
    while (1) {
        printf("Введите X (X > 53): ");
        if (!fgets(line, sizeof line, stdin)) return 0;
        char *end = NULL;
        double v = strtod(line, &end);
        if (end == line || (*end && *end!='\n' && *end!='\r')) {
            puts("Ошибка: нужно ввести число."); continue;
        }
        if (!isfinite(v) || v <= 53.0) {
            puts("Недопустимое X: по условию X должен быть строго больше 53."); continue;
        }
        *x = v; return 1;
    }
}

static int validate_x(double x) { return isfinite(x) && x > 53.0; }

static double calculate_q(double x) {
    if (x < 55.0) return 4.0 * log(x - 53.0) + 15.0;
    if (x <= 80.0) return ((x - 67.5) * (x - 67.5)) / 5.0 + 45.0;
    return 2.0 * (x - 80.0) + 60.0;
}

static State control(double q) {
    if (q < 30.0) return STATE_LOW;
    if (q <= 70.0) return STATE_NORMAL;
    return STATE_HIGH;
}

static const char *state_name(State s) {
    switch (s) {
        case STATE_LOW: return "НИЗКИЙ";
        case STATE_NORMAL: return "НОРМА";
        case STATE_HIGH: return "ВЫСОКИЙ";
        case STATE_WARNING: return "ПРЕДУПРЕЖДЕНИЕ";
        case STATE_ALARM: return "ТРЕВОГА";
        default: return "НЕИЗВЕСТНО";
    }
}

static void print_measurement(double x, double q, State s) {
    printf("X = %.4f | Q = %.4f | STATE = %s (код %d)\n", x, q, state_name(s), (int)s);
}

static void stats_init(Statistics *st) {
    st->min = st->max = st->last = st->sum = st->mean = 0.0;
    st->count = 0;
}
static void stats_add(Statistics *st, double q) {
    if (!st->count) st->min = st->max = q;
    if (q < st->min) st->min = q;
    if (q > st->max) st->max = q;
    st->last = q; st->sum += q; st->count++;
    st->mean = st->sum / (double)st->count;
}
static void stats_print(const Statistics *st) {
    if (!st->count) { puts("Статистика: нет измерений в заданном интервале."); return; }
    printf("Статистика Q: количество=%zu, min=%.4f, max=%.4f, среднее=%.4f, последнее=%.4f\n",
           st->count, st->min, st->max, st->mean, st->last);
}

static int process_stream(const char *filename, double low, double high, size_t fifo_window) {
    FILE *f = fopen(filename, "r");
    if (!f) { perror("Не удалось открыть входной файл"); return 0; }
    Statistics all, in_range; stats_init(&all); stats_init(&in_range);
    size_t line_no = 0, accepted = 0, rejected = 0;
    double fifo[MAX_WINDOW]; size_t fifo_count = 0, fifo_pos = 0; double fifo_sum = 0;
    char line[256];
    printf("\nФайл: %s | интервал X=[%.4f; %.4f]\n", filename, low, high);
    while (fgets(line, sizeof line, f)) {
        line_no++;
        char *p=line; while (*p==' '||*p=='\t') p++;
        if (*p=='\0'||*p=='\n'||*p=='#') continue;
        char *end=NULL; double value=strtod(p,&end);
        if (end==p || (*end && *end!='\n' && *end!='\r' && *end!=' ' && *end!='\t') || !validate_x(value)) {
            printf("Строка %zu пропущена: некорректная запись или X <= 53.\n", line_no); rejected++; continue;
        }
        double q=calculate_q(value); State s=control(q);
        accepted++; print_measurement(value,q,s); stats_add(&all,q);
        if (value >= low && value <= high) stats_add(&in_range,q);
        if (fifo_window>0) {
            if (fifo_count < fifo_window) {
                fifo[fifo_count++]=q; fifo_sum += q;
            } else {
                fifo_sum -= fifo[fifo_pos]; fifo[fifo_pos]=q; fifo_sum += q;
                fifo_pos=(fifo_pos+1)%fifo_window;
            }
            printf("  FIFO(%zu): среднее Q окна = %.4f\n", fifo_count, fifo_sum/(double)fifo_count);
        }
    }
    if (ferror(f)) puts("Предупреждение: ошибка чтения файла.");
    fclose(f);
    puts("\n--- Итог ---");
    printf("Обработано корректных: %zu; пропущено: %zu\n", accepted, rejected);
    puts("Статистика всех измерений:"); stats_print(&all);
    puts("Статистика Q для X в заданном интервале:"); stats_print(&in_range);
    return 1;
}

static int read_double_prompt(const char *prompt, double *out) {
    char line[256]; printf("%s", prompt);
    if (!fgets(line,sizeof line,stdin)) return 0;
    char *end=NULL; double v=strtod(line,&end);
    if (end==line || (*end && *end!='\n'&&*end!='\r') || !isfinite(v)) return 0;
    *out=v; return 1;
}

int main(void) {
    setlocale(LC_ALL, "");
    for (;;) {
        puts("\n=== Система мониторинга уровня заполнения ===");
        puts("1 — одиночный расчёт Q и контроль состояния");
        puts("2 — потоковая обработка файла + статистика интервала");
        puts("0 — выход");
        printf("Выберите режим: ");
        char choice[32]; if (!fgets(choice,sizeof choice,stdin)) break;
        if (choice[0]=='0') break;
        if (choice[0]=='1') {
            double x;
            if (read_x(&x)) print_measurement(x, calculate_q(x), control(calculate_q(x)));
        } else if (choice[0]=='2') {
            char filename[256]; double low, high; long w;
            printf("Имя файла (например input.txt): ");
            if (!fgets(filename,sizeof filename,stdin)) continue;
            filename[strcspn(filename,"\r\n")]=0;
            if (!filename[0]) { puts("Имя файла пустое."); continue; }
            if (!read_double_prompt("Нижняя граница интервала X: ",&low) ||
                !read_double_prompt("Верхняя граница интервала X: ",&high) ||
                low<=53.0 || high<low) { puts("Интервал некорректен: требуется 53 < lower <= upper."); continue; }
            printf("Размер FIFO-окна (0 — отключить, 1..%d): ",MAX_WINDOW);
            if (!fgets(choice,sizeof choice,stdin)) continue;
            w=strtol(choice,NULL,10);
            if (w<0 || w>MAX_WINDOW) { puts("Недопустимый размер FIFO."); continue; }
            process_stream(filename,low,high,(size_t)w);
        } else puts("Неизвестный режим. Выберите 0, 1 или 2.");
    }
    puts("Работа завершена.");
    return 0;
}
