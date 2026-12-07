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
void clear_input(void);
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

        if (scanf("%d", &menu) != 1) {
            clear_input();
            printf("Ошибка: нужно ввести число.\n");
            continue;
        }

        if (menu >= 1 && menu <= 6) {
            current_f = (menu % 2 != 0) ? math_Y : math_V;
            fn_name = (menu % 2 != 0) ? "Y(x)" : "V(x)";
        }

        switch (menu) {
        case 1:
        case 2:
            printf("Введите x: ");
            if (scanf("%lf", &x) != 1) {
                clear_input();
                printf("Ошибка: нужно ввести число.\n");
                break;
            }

            y = calculate(current_f, x, &err_msg);

            if (isnan(y)) printf("%s: ошибка -> %s\n", fn_name, err_msg);
            else printf("%s = %.6g\n", fn_name, y);
            break;

        case 3:
        case 4:
        case 5:
        case 6:
            printf("Тип интервала (1-[a,b], 2-(a,b), 3-(a,b], 4-[a,b)): ");
            if (scanf("%d", &type) != 1 || type < 1 || type > 4) {
                clear_input();
                printf("Неверный тип.\n");
                break;
            }

            printf("Введите a, b, dx: ");
            if (scanf("%lf %lf %lf", &a, &b, &dx) != 3) {
                clear_input();
                printf("Ошибка ввода границ.\n");
                break;
            }

            // ЕДИНЫЙ СПОСОБ: fill_array теперь сама проверяет границы
            n = fill_array(a, b, dx, type, x_arr);
            if (n == 0) {
                printf("Ошибка ввода границ, шаг <= 0 или превышен лимит (%d).\n", MAX_PTS);
                break;
            }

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
            if (scanf("%d", &fn) != 1 || fn < 1 || fn > 2) {
                clear_input();
                printf("Ошибка выбора.\n");
                break;
            }
            current_f = (fn == 1) ? math_Y : math_V;

            printf("Тип интервала (1-4): ");
            if (scanf("%d", &type) != 1 || type < 1 || type > 4) {
                clear_input();
                printf("Неверный тип.\n");
                break;
            }

            printf("Введите a, b, dx: ");
            if (scanf("%lf %lf %lf", &a, &b, &dx) != 3) {
                clear_input();
                printf("Ошибка ввода.\n");
                break;
            }

            y_arr = make_array(current_f, a, b, dx, type, &arr_sz);

            if (arr_sz == 0) {
                free(y_arr);
                printf("Ошибка ввода границ, шаг <= 0, превышен лимит или пустой промежуток.\n");
                break;
            }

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

        case 8:
            printf("Выберите функцию для П32 (1-Y, 2-V): ");
            if (scanf("%d", &fn) != 1 || fn < 1 || fn > 2) {
                clear_input();
                break;
            }
            current_f = (fn == 1) ? math_Y : math_V;
            fn_name = (fn == 1) ? "Y(x)" : "V(x)";

            // 1. Набор введённых аргументов
            printf("\n--- 1. Набор введенных аргументов ---\n");
            printf("Введите количество аргументов N (до %d): ", MAX_PTS);
            if (scanf("%d", &n_rand) != 1 || n_rand < 1 || n_rand > MAX_PTS) {
                clear_input();
                break;
            }

            printf("Введите %d значений x: ", n_rand);
            for (i = 0; i < n_rand; i++) {
                if (scanf("%lf", &x_arr[i]) != 1) {
                    clear_input();
                    n_rand = 0; // Сбрасываем, чтобы пропустить вывод
                    break;
                }
            }
            for (i = 0; i < n_rand; i++) {
                y = calculate(current_f, x_arr[i], &err_msg);
                if (isnan(y)) printf("  %s(%.4f) = ошибка -> %s\n", fn_name, x_arr[i], err_msg);
                else printf("  %s(%.4f) = %.6g\n", fn_name, x_arr[i], y);
            }

            // 2. Десять аргументов по xmin и dx
            printf("\n--- 2. Десять аргументов с шагом ---\n");
            printf("Введите xmin и dx: ");
            if (scanf("%lf %lf", &a, &dx) != 2) {
                clear_input();
                break;
            }
            for (i = 0; i < 10; i++) {
                x = a + i * dx;
                y = calculate(current_f, x, &err_msg);
                if (isnan(y)) printf("  %s(%.4f) = ошибка -> %s\n", fn_name, x, err_msg);
                else printf("  %s(%.4f) = %.6g\n", fn_name, x, y);
            }

            // 3. N случайных аргументов
            printf("\n--- 3. N случайных аргументов ---\n");
            printf("Введите N, xmin, xmax: ");
            if (scanf("%d %lf %lf", &n_rand, &rand_a, &rand_b) != 3) {
                clear_input();
                break;
            }
            for (i = 0; i < n_rand; i++) {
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
    puts("|  V(x) = 1.5*x^2 - tg(x),             [-2; 2]     |");
    puts("|         e^(x+1) + sqrt(x^3),         x > 2       |");
    puts("|         (2/3)*sin(x^2) + ln|x|,      x < -2      |");
    puts("----------------------------------------------------");
}

// Очищает поток ввода от случайного мусора (букв, лишних пробелов)
void clear_input(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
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
        if (x > 2.0 && x + 1.0 > MAX_X) return "выход за выбранное ограничение";

        // ИСПРАВЛЕНИЕ: Проверяем косинус, чтобы точно ловить разрывы (включая 1.5708)
        if (x >= -2.0 && x <= 2.0) {
            if (fabs(cos(x)) < 0.001) return "разрыв tg(x)";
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
    int left_ok = 0, right_ok = 0;
    switch (type) {
    case 1: left_ok = (x >= a - eps); right_ok = (x <= b + eps); break; // [a,b]
    case 2: left_ok = (x > a + eps); right_ok = (x < b - eps); break;   // (a,b)
    case 3: left_ok = (x > a + eps); right_ok = (x <= b + eps); break;  // (a,b]
    case 4: left_ok = (x >= a - eps); right_ok = (x < b - eps); break;  // [a,b)
    default: return 0;
    }
    return left_ok && right_ok;
}

int fill_array(double a, double b, double dx, int type, double* arr) {
    if (a > b || dx <= 0 || (b - a) / dx >= MAX_PTS) {
        return 0;
    }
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
    if (n == 0) {
        *count = 0;
        return arr;
    }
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
