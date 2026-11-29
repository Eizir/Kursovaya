#include <stdio.h>
#include <math.h>
#include <locale.h>

/* Прототипы функций */
double read_x(void);
double calculate_q(double x);
int control(double q);

/* Чтение X с проверкой ввода (возвращает значение) */
double read_x(void)
{
    double x;
    int result;

    do {
        result = scanf("%lf", &x);
        if (result != 1) {
            printf("Ошибка ввода. Введите число: ");
            while (getchar() != '\n'); /* очистка буфера */
        } else if (x <= 53.0) {
            printf("X должен быть больше 53 (из-за логарифма). Введите снова: ");
            result = 0;
        }
    } while (result != 1);

    return x;
}

/* Расчёт показателя Q по значению X */
double calculate_q(double x)
{
    if (x < 55.0) {
        /* 4*ln(X - 53) + 15, при X > 53 */
        return 4.0 * log(x - 53.0) + 15.0;
    } else if (x <= 80.0) {
        /* ((X - 67.5)^2)/5 + 45 */
        return (x - 67.5) * (x - 67.5) / 5.0 + 45.0;
    } else {
        /* 2*(X - 80) + 60 */
        return 2.0 * (x - 80.0) + 60.0;
    }
}

/* Заглушка перехода состояний (CONTROL).
   Возвращает код состояния по порогам Q:
   0 — низкий уровень,
   1 — нормальный,
   2 — высокий.
*/
int control(double q)
{
    if (q < 30.0) {
        return 0; /* низкий */
    } else if (q <= 70.0) {
        return 1; /* нормальный */
    } else {
        return 2; /* высокий */
    }
}

int main(void)
{
    setlocale(LC_ALL, "RUS");

    double x;
    double q;
    int state;

    printf("Программа расчёта показателя Q по значению X.\n");
    printf("Система мониторинга уровня заполнения.\n");
    printf("Введите X (X > 53): ");

    x = read_x();
    q = calculate_q(x);
    state = control(q);

    printf("Q(%.2f) = %.4f\n", x, q);
    printf("Состояние (STATE): %d\n", state);

    return 0;
}
