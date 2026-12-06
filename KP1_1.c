/*
 * Курсовой проект. Основы программирования.
 * Работа с функциями Y(x) и V(x). Вариант 15.
 *
 * Y(x) = 2 * sin(pi*x) * sin(3*pi*x) - 0.5
 * V(x) = 1.5*x^2 - tan(x),               -2 <= x <= 2
 *        e^(x+1) + sqrt(x^3),            x > 2
 *        (2/3)*sin(x^2) + ln|x|,         x < -2
 */

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>

#define MAX_X       700.0    /* выбранное ограничение расчёта */
#define MAX_PTS     200      /* ограничение точек */
#define WIDTH       60       /* ширина графика */
#define PRECISION   1e-9     
#define PI_VAL      3.14159265358979323846

typedef double (*MathFunc)(double);

/* Объявления функций */
void show_info(void);
double math_Y(double x);
double math_V(double x);
const char* check_error(MathFunc f, double x);
double calculate(MathFunc f, double x, const char** err);
int is_in_interval(double x, double a, double b, int type);
int fill_array(double a, double b, double dx, int type, double* arr);

/* Функции для 2-й задачи */
double* make_array(MathFunc f, double a, double b, double dx, int type, int* count);
void sort_array(double* arr, int n, char dir);

int main(void)
{
    int menu, type, fn, i, n, is_found, col, pt_col, axis_col, arr_sz;
    double a, b, dx, x, y, ymin, ymax;
    double x_arr[MAX_PTS];
    double* y_arr;
    const char* err_msg;
    const char* fn_name = "";
    char sort_dir;
    MathFunc current_f = NULL;

    // Переменные для П32
    int n_rand;
    double rand_a, rand_b;

    system("chcp 1251 > nul");
    setlocale(LC_CTYPE, ".UTF8");
    srand((unsigned)time(NULL));

    show_info();

    do {
        printf("\n=== МЕНЮ ===\n");
        printf("1. Y(x) в точке\n");
        printf("2. V(x) в точке\n");
        printf("3. Таблица Y(x)\n");
        printf("4. Таблица V(x)\n");
        printf("5. График Y(x)\n");
        printf("6. График V(x)\n");
        printf("7. Сортировка (Задача 2)\n");
        printf("8. Наборы аргументов и случайные числа (П32)\n");
        printf("0. Выход\n");
        printf("Укажите пункт: ");

        if (scanf("%d", &menu) != 1) return 1;

        // Защита для пунктов, где нужен выбор функции
        if (menu >= 1 && menu <= 6) {
            current_f = (menu % 2 != 0) ? math_Y : math_V;
            fn_name = (menu % 2 != 0) ? "Y(x)" : "V(x)";
        }

        switch (menu) {
        case 1:
        case 2:
            printf("Введите x: ");
            if (scanf("%lf", &x) != 1) return 1;

            y = calculate(current_f, x, &err_msg); // Сначала сохраняем в y

            if (isnan(y)) printf("%s: ошибка -> %s\n", fn_name, err_msg);
            else printf("%s = %.6g\n", fn_name, y);
            break;

        case 3:
        case 4:
        case 5:
        case 6:
            printf("Тип интервала (1-[a,b], 2-(a,b), 3-(a,b], 4-[a,b)): ");
            if (scanf("%d", &type) != 1 || type < 1 || type > 4) {
                printf("Неверный тип.\n");
                break;
            }

            printf("Введите a, b, dx: ");
            if (scanf("%lf %lf %lf", &a, &b, &dx) != 3) return 1;

            // Здесь a == b (вырожденный отрезок) пропускается, что правильно
            if (a > b || dx <= 0 || (b - a) / dx >= MAX_PTS) {
                printf("Ошибка ввода границ или превышен лимит (%d).\n", MAX_PTS);
                break;
            }

            n = fill_array(a, b, dx, type, x_arr);
            if (n == 0) { printf("Нет точек для обработки.\n"); break; }

            if (menu == 3 || menu == 4) {
                printf("\nТаблица %s\n", fn_name);
                printf("%10s %15s\n", "x", fn_name);

                for (i = 0; i < n; i++) {
                    y = calculate(current_f, x_arr[i], &err_msg);
                    if (isnan(y)) printf("%10.4f %15s  %s\n", x_arr[i], "---", err_msg);
                    else printf("%10.4f %15.6g\n", x_arr[i], y);
                }
            }
            else {
                ymin = 0; ymax = 0; is_found = 0;

                // ОДИН проход для нахождения минимума и максимума (как в ревью)
                for (i = 0; i < n; i++) {
                    y = calculate(current_f, x_arr[i], &err_msg);
                    if (isnan(y)) continue;
                    if (!is_found || y < ymin) ymin = y;
                    if (!is_found || y > ymax) ymax = y;
                    is_found = 1;
                }

                if (!is_found) { printf("Нельзя построить график.\n"); break; }
                if (ymin > 0) ymin = 0;
                if (ymax < 0) ymax = 0;

                axis_col = (ymin <= 0 && ymax >= 0 && ymax > ymin) ? (int)((0 - ymin) / (ymax - ymin) * (WIDTH - 1) + 0.5) : -1;
                printf("\nГрафик %s: y от %g до %g\n\n", fn_name, ymin, ymax);

                for (i = 0; i < n; i++) {
                    y = calculate(current_f, x_arr[i], &err_msg);
                    pt_col = -1;
                    if (!isnan(y)) pt_col = (ymax > ymin) ? (int)((y - ymin) / (ymax - ymin) * (WIDTH - 1) + 0.5) : WIDTH / 2;

                    printf("%10.4f :", x_arr[i]);
                    for (col = 0; col < WIDTH; col++)
                        putchar(col == pt_col ? '*' : (col == axis_col ? '|' : ' '));
                    printf("\n");
                }
            }
            break;

        case 7:
            printf("Функция (1-Y, 2-V): ");
            if (scanf("%d", &fn) != 1 || fn < 1 || fn > 2) break;
            current_f = (fn == 1) ? math_Y : math_V;

            printf("Тип интервала: ");
            if (scanf("%d", &type) != 1) return 1;
            printf("Введите a, b, dx: ");
            if (scanf("%lf %lf %lf", &a, &b, &dx) != 3) return 1;

            y_arr = make_array(current_f, a, b, dx, type, &arr_sz);

            if (arr_sz == 0) { free(y_arr); printf("Пусто.\n"); break; }

            printf("\nИсходный массив:\n");
            for (i = 0; i < arr_sz; i++) {
                if (isnan(y_arr[i])) printf("[%d]: NaN\n", i + 1);
                else printf("[%d]: %.6g\n", i + 1, y_arr[i]);
            }

            printf("\nСортировка ('a' - возр., 'd' - убыв.): ");
            scanf(" %c", &sort_dir);

            sort_array(y_arr, arr_sz, sort_dir);

            printf("\nРезультат:\n");
            for (i = 0; i < arr_sz; i++) {
                if (isnan(y_arr[i])) printf("[%d]: NaN\n", i + 1);
                else printf("[%d]: %.6g\n", i + 1, y_arr[i]);
            }

            free(y_arr);
            break;

        case 8: // П32 - Обработка наборов и случайных значений
            printf("Выберите функцию для П32 (1-Y, 2-V): ");
            if (scanf("%d", &fn) != 1 || fn < 1 || fn > 2) break;
            current_f = (fn == 1) ? math_Y : math_V;
            fn_name = (fn == 1) ? "Y(x)" : "V(x)";

            printf("\n--- Ввод 10 аргументов (xmin и dx) ---\n");
            for (i = 0; i < 10; i++) {
                printf("Пара %d: введите xmin и dx: ", i + 1);
                if (scanf("%lf %lf", &a, &dx) != 2) return 1;

                y = calculate(current_f, a, &err_msg); // Проверка для каждого элемента
                if (isnan(y)) printf("  %s(%.2f) = ошибка -> %s\n", fn_name, a, err_msg);
                else printf("  %s(%.2f) = %.6g\n", fn_name, a, y);
            }

            printf("\n--- Генерация N случайных аргументов ---\n");
            printf("Введите N и границы [a, b]: ");
            if (scanf("%d %lf %lf", &n_rand, &rand_a, &rand_b) != 3) return 1;

            for (i = 0; i < n_rand; i++) {
                // Формула генерации случайного числа
                x = rand_a + (rand_b - rand_a) * rand() / (RAND_MAX + 1.0);

                y = calculate(current_f, x, &err_msg);
                if (isnan(y)) printf("  %s(%.4f) = ошибка -> %s\n", fn_name, x, err_msg);
                else printf("  %s(%.4f) = %.6g\n", fn_name, x, y);
            }
            break;

        case 0:
            printf("Конец работы.\n");
            break;
        default:
            printf("Нет такого пункта.\n");
            break;
        }
    } while (menu != 0);

    return 0;
}

/* --- Реализация --- */

void show_info(void) {
    puts("----------------------------------------------------");
    puts("|                 КУРСОВАЯ РАБОТА                  |");
    puts("|      Вариант 15. Левашов Д.И. (6ИД-261)          |");
    puts("|                                                  |");
    puts("|  Y(x) = 2*sin(pi*x)*sin(3*pi*x) - 0.5            |");
    puts("|                                                  |");
    puts("|  V(x) = 1.5*x^2 - tg(x),             [-2; 2]     |");
    puts("|         e^(x+1) + sqrt(x^3),         x > 2       |");
    puts("|         (2/3)*sin(x^2) + ln|x|,      x < -2      |");
    puts("----------------------------------------------------");
}

double math_Y(double x) {
    return 2.0 * sin(PI_VAL * x) * sin(3.0 * PI_VAL * x) - 0.5;
}

double math_V(double x) {
    if (x < -2.0) return (2.0 / 3.0) * sin(x * x) + log(fabs(x));
    if (x <= 2.0) return 1.5 * x * x - tan(x);
    return exp(x + 1.0) + sqrt(x * x * x);
}

const char* check_error(MathFunc f, double x) {
    if (!isfinite(x)) return "не число";
    if (f == math_Y) return NULL;

    if (f == math_V) {
        // Изменено на "выбранное ограничение расчёта" согласно ревью
        if (x > 2.0 && x + 1.0 > MAX_X) return "выход за выбранное ограничение";
        if (x >= -2.0 && x <= 2.0) {
            if (fabs(fabs(x) - PI_VAL / 2.0) < 1e-6) return "разрыв tg(x)";
        }
    }
    return NULL;
}

double calculate(MathFunc f, double x, const char** err) {
    double res;

    *err = check_error(f, x);
    if (*err != NULL) return NAN;

    res = f(x);

    if (!isfinite(res)) {
        *err = "выход за границы";
        return NAN;
    }
    return res;
}

int is_in_interval(double x, double a, double b, int type) {
    double eps = PRECISION * (fabs(a) + fabs(b) + 1);
    int left = (type == 1 || type == 4) ? (x >= a - eps) : (x > a + eps);
    int right = (type == 1 || type == 3) ? (x <= b + eps) : (x < b - eps);
    return left && right;
}

int fill_array(double a, double b, double dx, int type, double* arr) {
    int cnt = 0, steps = (int)((b - a) / dx + PRECISION) + 1;

    for (int i = 0; i < steps; i++) {
        double x = a + i * dx;
        if (is_in_interval(x, a, b, type)) {
            arr[cnt++] = x;
        }
    }
    return cnt;
}

double* make_array(MathFunc f, double a, double b, double dx, int type, int* count) {
    const char* err;
    double* arr = (double*)malloc(MAX_PTS * sizeof(double));
    int n = fill_array(a, b, dx, type, arr);

    for (int i = 0; i < n; i++) {
        arr[i] = calculate(f, arr[i], &err);
    }

    *count = n;
    return arr;
}

void sort_array(double* arr, int n, char dir) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {

            if (isnan(arr[j]) && !isnan(arr[j + 1])) {
                double t = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = t;
            }
            else if (!isnan(arr[j]) && !isnan(arr[j + 1])) {
                if ((dir == 'a' || dir == 'A') && arr[j] > arr[j + 1]) {
                    double t = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = t;
                }
                else if ((dir == 'd' || dir == 'D') && arr[j] < arr[j + 1]) {
                    double t = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = t;
                }
            }
        }
    }
}
