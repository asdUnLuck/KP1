/*
 * Курсовой проект. Основы программирования.
 * Работа с функциями Y(x) и V(x). Вариант 15.
 *
 * Y(x) = 2 * sin(pi*x) * sin(3*pi*x) - 0.5
 * 
 *         1.5*x^2 - tan(x),              -2 <= x <= 2
 * V(x) =  e^(x+1) + sqrt(x^3),           x > 2
 *        (2/3)*sin(x^2) + ln|x|,         x < -2
 */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>
#include <float.h>
#include <limits.h>

#define PI 3.14159265358979323846
#define GRAPH_WIDTH 60 /*Ширина графика*/

typedef double (*TFun)(double);

/*Y(x); при переполнении возвращает HUGE_VAL*/
double math_Y(double x);
/*V(x) по трём ветвям; проверяет ОДЗ и переполнение*/
double math_V(double x);
/*Формирует массив y для f на интервале.
count — обязательный выходной параметр (размер массива).
x_out — необязательный (если NULL, массив x освобождается).*/
double* tabl_func(TFun f, double a, double b, double dx, int type, double** x_out, int* count);
/*Сортирует массив; HUGE_VAL уводит в конец*/
double* sort_func(double* arr, int n, char dir);

int main(void)
{
    int menu, type, fn, i, count, rc, col, pt_col, axis_col, found;
    double a, b, dx, x, y, ymin, ymax;
    double* x_arr, * y_arr;
    char sort_dir;
    char* func_name = "";
    TFun f = NULL;

    system("chcp 1251 > nul");
    setlocale(LC_CTYPE, ".UTF8");
    srand((unsigned)time(NULL));

    printf("Курсовой проект. Вариант 15. Левашов Д.И. (6ИД-261)\n");
    printf("\nY(x) = 2*sin(pi*x)*sin(3*pi*x) - 0.5\n");
    printf("\n       1.5*x^2 - tan(x),             -2 <= x <= 2\n");
    printf("V(x) = exp(x+1) + sqrt(x^3),          x > 2\n");
    printf("       (2/3)*sin(x^2) + ln|x|,        x < -2\n");
    printf("\nДробные числа вводите через точку.\n");

    do {
        printf("\n=== МЕНЮ ===\n");
        printf("Y(x) = 2*sin(pi*x)*sin(3*pi*x) - 0.5\n");
        printf("V(x) = 1.5*x^2 - tan(x) [-2;2]; exp(x+1)+sqrt(x^3) x>2; (2/3)*sin(x^2)+ln|x| x<-2\n");
        printf("Вычисление в точке:\n 1 - Y(x)\n 2 - V(x)\n");
        printf("Табулирование:\n 3 - таблица Y(x)\n 4 - таблица V(x)\n");
        printf("Графики:\n 5 - график Y(x)\n 6 - график V(x)\n");
        printf("Дополнительно:\n");
        printf(" 7 - сортировка значений (задача 2)\n");
        printf(" 8 - набор введенных аргументов (П32)\n");
        printf(" 9 - 10 точек с шагом (П32)\n");
        printf("10 - N случайных значений (П32)\n");
        printf(" 0 - выход\n");
        printf("Укажите пункт: ");

        rc = scanf("%d", &menu);
        if (rc != 1) {
            printf("Ошибка ввода.\n");
            break;
        }

        if (menu >= 1 && menu <= 6) {
            if (menu == 1 || menu == 3 || menu == 5) {
                f = math_Y;
                func_name = "Y(x)";
            }
            else {
                f = math_V;
                func_name = "V(x)";
            }
        }
        else if (menu >= 7 && menu <= 10) {
            printf("Функция (1-Y, 2-V): ");
            rc = scanf("%d", &fn);
            if (rc != 1) {
                printf("Ошибка ввода.\n");
                break;
            }
            if (fn < 1 || fn > 2) {
                printf("Неверный выбор.\n");
                continue;
            }
            f = (fn == 1) ? math_Y : math_V;
            func_name = (fn == 1) ? "Y(x)" : "V(x)";
        }

        switch (menu) {
        case 1:
        case 2:
            printf("Введите x: ");
            rc = scanf("%lf", &x);
            if (rc != 1) {
                printf("Ошибка ввода.\n");
                break;
            }
            y = f(x);
            if (y == HUGE_VAL)
                printf("%s: не определена\n", func_name);
            else
                printf("%s = %.12g\n", func_name, y);
            break;

        case 3:
        case 4:
        case 5:
        case 6:
            printf("Тип интервала (1-[a,b], 2-(a,b), 3-(a,b], 4-[a,b)): ");
            rc = scanf("%d", &type);
            if (rc != 1) {
                printf("Ошибка ввода.\n");
                break;
            }
            if (type < 1 || type > 4) {
                printf("Неверный тип.\n");
                break;
            }

            printf("Введите a, b, dx: ");
            rc = scanf("%lf %lf %lf", &a, &b, &dx);
            if (rc != 3) {
                printf("Ошибка ввода.\n");
                break;
            }

            y_arr = tabl_func(f, a, b, dx, type, &x_arr, &count);
            if (y_arr == NULL || count == 0) {
                printf("Нет точек на промежутке.\n");
                break;
            }

            if (menu == 3 || menu == 4) {
                printf("\nТаблица %s\n", func_name);
                printf("%16s %16s\n", "x", func_name);
                for (i = 0; i < count; i++) {
                    if (y_arr[i] == HUGE_VAL)
                        printf("%16.12g %16s\n", x_arr[i], "---");
                    else
                        printf("%16.12g %16.12g\n", x_arr[i], y_arr[i]);
                }
            }
            else {
                ymin = 0; ymax = 0; found = 0;
                for (i = 0; i < count; i++) {
                    if (y_arr[i] == HUGE_VAL) continue;
                    if (!found || y_arr[i] < ymin) ymin = y_arr[i];
                    if (!found || y_arr[i] > ymax) ymax = y_arr[i];
                    found = 1;
                }
                if (!found) {
                    printf("Нет допустимых значений для графика.\n");
                }
                else {
                    if (ymin > 0) ymin = 0;
                    if (ymax < 0) ymax = 0;

                    axis_col = (ymin <= 0 && ymax >= 0 && ymax > ymin)
                        ? (int)((0 - ymin) / (ymax - ymin) * (GRAPH_WIDTH - 1) + 0.5)
                        : -1;

                    printf("\nГрафик %s: y от %g до %g, ось Y (y=0): |\n\n",
                        func_name, ymin, ymax);

                    for (i = 0; i < count; i++) {
                        pt_col = -1;
                        if (y_arr[i] != HUGE_VAL) {
                            if (ymax > ymin)
                                pt_col = (int)((y_arr[i] - ymin) / (ymax - ymin) * (GRAPH_WIDTH - 1) + 0.5);
                            else
                                pt_col = GRAPH_WIDTH / 2;
                        }
                        printf("%16.12g :", x_arr[i]);
                        for (col = 0; col < GRAPH_WIDTH; col++) {
                            if (col == pt_col) putchar('*');
                            else if (col == axis_col) putchar('|');
                            else putchar(' ');
                        }
                        printf("\n");
                    }
                }
            }

            free(x_arr);
            free(y_arr);
            break;

        case 7:
            printf("Тип интервала (1-4): ");
            rc = scanf("%d", &type);
            if (rc != 1) {
                printf("Ошибка ввода.\n");
                break;
            }
            if (type < 1 || type > 4) {
                printf("Неверный тип.\n");
                break;
            }

            printf("Введите a, b, dx: ");
            rc = scanf("%lf %lf %lf", &a, &b, &dx);
            if (rc != 3) {
                printf("Ошибка ввода.\n");
                break;
            }

            y_arr = tabl_func(f, a, b, dx, type, NULL, &count);
            if (y_arr == NULL || count == 0) {
                printf("Нет точек на промежутке.\n");
                break;
            }

            printf("\nИсходный массив:\n");
            for (i = 0; i < count; i++) {
                if (y_arr[i] == HUGE_VAL)
                    printf("[%d]: не определена\n", i + 1);
                else
                    printf("[%d]: %.12g\n", i + 1, y_arr[i]);
            }

            printf("\nСортировка ('a' - возр., 'd' - убыв.): ");
            rc = scanf(" %c", &sort_dir);
            if (rc != 1) {
                free(y_arr);
                printf("Ошибка ввода.\n");
                break;
            }

            y_arr = sort_func(y_arr, count, sort_dir);

            printf("\nРезультат:\n");
            for (i = 0; i < count; i++) {
                if (y_arr[i] == HUGE_VAL)
                    printf("[%d]: не определена\n", i + 1);
                else
                    printf("[%d]: %.12g\n", i + 1, y_arr[i]);
            }

            free(y_arr);
            break;

        case 8:
            printf("Введите количество аргументов N: ");
            rc = scanf("%d", &count);
            if (rc != 1) {
                printf("Ошибка ввода.\n");
                break;
            }
            if (count < 1) {
                printf("Ошибка количества.\n");
                break;
            }
            for (i = 0; i < count; i++) {
                printf("x[%d] = ", i + 1);
                rc = scanf("%lf", &x);
                if (rc != 1) {
                    printf("Ошибка ввода.\n");
                    break;
                }
                y = f(x);
                if (y == HUGE_VAL)
                    printf("  не определена\n");
                else
                    printf("  %s = %.12g\n", func_name, y);
            }
            break;

        case 9:
            printf("Введите xmin и dx: ");
            rc = scanf("%lf %lf", &a, &dx);
            if (rc != 2) {
                printf("Ошибка ввода.\n");
                break;
            }
            if (dx == 0.0) {
                printf("Шаг не может быть равен 0.\n");
                break;
            }
            for (i = 0; i < 10; i++) {
                x = a + i * dx;
                y = f(x);
                if (y == HUGE_VAL)
                    printf("  x=%.12g: не определена\n", x);
                else
                    printf("  x=%.12g: %s = %.12g\n", x, func_name, y);
            }
            break;

        case 10:
            printf("Введите N, xmin, xmax: ");
            rc = scanf("%d %lf %lf", &count, &a, &b);
            if (rc != 3) {
                printf("Ошибка ввода.\n");
                break;
            }
            if (count < 1 || a >= b) {
                printf("Ошибка: N > 0 и xmin < xmax.\n");
                break;
            }
            for (i = 0; i < count; i++) {
                x = a + (b - a) * (double)rand() / RAND_MAX;
                y = f(x);
                if (y == HUGE_VAL)
                    printf("  x=%.12g: не определена\n", x);
                else
                    printf("  x=%.12g: %s = %.12g\n", x, func_name, y);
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

double math_Y(double x)
{
    if (fabs(x) > DBL_MAX / (3.0 * PI)) return HUGE_VAL;
    return 2.0 * sin(PI * x) * sin(3.0 * PI * x) - 0.5;
}

double math_V(double x)
{
    if (x < -2.0) {
        if (x < -sqrt(DBL_MAX)) return HUGE_VAL;
        return (2.0 / 3.0) * sin(x * x) + log(fabs(x));
    }
    if (x <= 2.0) {
        if (fabs(cos(x)) < 4.0 * DBL_EPSILON) return HUGE_VAL;
        return 1.5 * x * x - tan(x);
    }
    if (x + 1.0 > log(DBL_MAX)) return HUGE_VAL;
    return exp(x + 1.0) + sqrt(x * x * x);
}

double* tabl_func(TFun f, double a, double b, double dx, int type,
    double** x_out, int* count)
{
    int n, start, end, cnt, i;
    double span, x, eps;
    double* x_arr;
    double* y_arr;

    if (count == NULL) return NULL;
    *count = 0;

    if (dx <= 0.0 || a > b) return NULL;

    eps = 8.0 * DBL_EPSILON * (fabs(a) + fabs(b) + fabs(dx) + 1.0);

    span = b - a;
    if (span / dx > (double)INT_MAX) return NULL;

    n = 0;
    for (i = 0; ; i++) {
        x = a + i * dx;
        if (x > b + eps) break;
        n++;
        if (n > INT_MAX - 1) return NULL;
    }
    if (n == 0) return NULL;

    start = 0;
    end = n - 1;

    if (type == 2 || type == 3) start = 1;
    if (type == 2 || type == 4) {
        x = a + (n - 1) * dx;
        if (fabs(x - b) <= eps) end = n - 2;
    }

    cnt = end - start + 1;
    if (cnt <= 0) return NULL;

    x_arr = (double*)malloc(cnt * sizeof(double));
    if (x_arr == NULL) return NULL;

    for (i = 0; i < cnt; i++) {
        x = a + (start + i) * dx;
        if (fabs(x - a) <= eps) x = a;
        if (fabs(x - b) <= eps) x = b;
        x_arr[i] = x;
    }

    y_arr = (double*)malloc(cnt * sizeof(double));
    if (y_arr == NULL) {
        free(x_arr);
        return NULL;
    }

    for (i = 0; i < cnt; i++) {
        y_arr[i] = f(x_arr[i]);
    }

    if (x_out != NULL) *x_out = x_arr;
    else free(x_arr);

    *count = cnt;
    return y_arr;
}

double* sort_func(double* arr, int n, char dir)
{
    int i, j, inv1, inv2;
    double t;

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            inv1 = (arr[j] == HUGE_VAL);
            inv2 = (arr[j + 1] == HUGE_VAL);

            if (inv1 && !inv2) {
                t = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = t;
            }
            else if (!inv1 && !inv2) {
                if ((dir == 'a' || dir == 'A') && arr[j] > arr[j + 1]) {
                    t = arr[j];
                    arr[j] = arr[j + 1];
                    arr[j + 1] = t;
                }
                else if ((dir == 'd' || dir == 'D') && arr[j] < arr[j + 1]) {
                    t = arr[j];
                    arr[j] = arr[j + 1];
                    arr[j + 1] = t;
                }
            }
        }
    }
    return arr;
}
