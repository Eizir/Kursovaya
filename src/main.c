#include <stdio.h>
#include <string.h>
#include <locale.h>
#ifdef _WIN32
#include <windows.h>
#endif
#include "calculations.h"
#include "file_processing.h"

int main(void)
{
    char choice[32], filename[512];
    double x, q;
    int status;
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    setlocale(LC_NUMERIC, "C");
    puts("Цифровой двойник технологического процесса.");
    puts("Вариант 4: мониторинг реактора, уровень заполнения X (%).");
    puts("Программа считает Q по X и определяет состояние процесса.");
    for (;;) {
        puts("\n1 - одиночный расчёт Q и контроль");
        puts("2 - обработка файла и статистика Q[1..21]");
        puts("0 - выход");
        printf("Выберите режим: ");
        status = read_line(stdin, choice, sizeof choice);
        if (status == 0 || status == -2) break;
        if (status == -1) { puts("Некорректный режим."); continue; }
        if (strcmp(choice, "0") == 0) break;
        if (strcmp(choice, "1") == 0) {
            for (;;) {
                printf("Введите X (уровень заполнения, %%): ");
                status = read_x(stdin, &x);
                if (status == 0 || status == -2) break;
                if (status == -1) {
                    puts("Ошибка: введите одно конечное число.");
                    continue;
                }
                if (!validate_x(x)) {
                    printf("Ошибка: %s.\n", x_error(x));
                    continue;
                }
                break;
            }
            if (status == 0 || status == -2) break;
            q = compute_q(x);
            printf("X = %.4f %% | Q = %.4f | STATE = %s (код %d) | X: %s\n",
                   x, q, state_name(control(q)), (int)control(q),
                   x >= X_BOUND_1 && x <= X_BOUND_2 ? "штатный режим" : "отклонение");
        } else if (strcmp(choice, "2") == 0) {
            printf("Имя файла (Enter - %s): ", DEFAULT_FILE);
            status = read_line(stdin, filename, sizeof filename);
            if (status == 0 || status == -2) break;
            if (status == -1) { puts("Слишком длинное имя файла."); continue; }
            if (process_stream(filename[0] ? filename : DEFAULT_FILE) == NOT_IMPLEMENTED)
                puts("Обработка файла и статистика будут реализованы на следующих этапах.");
        } else {
            puts("Неизвестный режим. Выберите 0, 1 или 2.");
        }
    }
    puts("Работа завершена.");
    return 0;
}
