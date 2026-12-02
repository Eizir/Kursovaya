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
    /* Стабильная обработка десятичных чисел независимо от локали ОС. */
    setlocale(LC_NUMERIC, "C");
    for (;;) {
        puts("\n=== Мониторинг реактора: уровень заполнения (вариант 4) ===");
        puts("1 - одиночный расчёт Q и контроль");
        puts("2 - обработка файла и статистика Q[1..21]");
        puts("0 - выход");
        printf("Выберите режим: ");
        status = read_line(stdin, choice, sizeof choice);
        if (status == 0 || status == -2) break;
        if (status == -1) { puts("Некорректный режим."); continue; }
        if (strcmp(choice, "0") == 0) break;
        if (strcmp(choice, "1") == 0) {
            if (!read_x(&x)) break;
            if (compute_q(x, &q) == 0)
                print_measurement(x, q, control(q));
        } else if (strcmp(choice, "2") == 0) {
            printf("Имя файла (Enter — %s): ", DEFAULT_FILE);
            status = read_line(stdin, filename, sizeof filename);
            if (status == 0 || status == -2) break;
            if (status == -1) { puts("Слишком длинное имя файла."); continue; }
            process_stream(filename[0] ? filename : DEFAULT_FILE);
        } else {
            puts("Неизвестный режим. Выберите 0, 1 или 2.");
        }
    }
    puts("Работа завершена.");
    return 0;
}
