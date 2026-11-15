/*
 * Курсовой проект «Разработка программы табулирования функции»
 * Подзадача 1. Вариант 15 (Левашов Дмитрий Игоревич, группа 6ИД-261)
 *
 * Y(x) = 2 * sin(pi*x) * sin(3*pi*x) - 0.5
 *
 *        | 1.5 * x^2 - tan(x),             -2 <= x <= 2
 * V(x) = | e^(x+1) + sqrt(x^3),             x > 2
 *        | (2/3) * sin(x^2) + ln|x|,        x < -2
 */

#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <math.h>
#include <locale.h>
#include <float.h>

#define EPS         1e-9   // точность
#define EXP_LIMIT   700.0  // предел для экспоненты
#define GRAPH_WIDTH 60     // ширина графика
#define MAX_POINTS  500    // макс. кол-во точек
#define PI          3.14159265358979323846

double calcFuncY(double x);
double calcFuncV(double x);

int checkOdzY(double x);
int checkOdzV(double x);
int checkOdz(int choice, double x);

int checkLimitY(double x);
int checkLimitV(double x);
int checkLimit(int choice, double x);

int canCalculate(int choice, double x);
double getFuncValue(int choice, double x);

int calcPointsCount(double xmin, double xmax, double dx);
int getStartIdx(int type);
int getEndIdx(int type, double xmin, double xmax, double dx, int n);

double findMinY(int choice, double xmin, double dx, int i_first, int i_last);
double findMaxY(int choice, double xmin, double dx, int i_first, int i_last);

int convertToGraphCol(double y, double ymin, double ymax, int width);
int getAxisCol(double ymin, double ymax, int width);
char getSymbol(int col, int point_col, int axis_col);

int main(void)
{
    int choice, action, type;
    double xmin, xmax, dx;
    double x, y, ymin, ymax;
    int n, i, i_first, i_last, col, point_col, axis_col;
    int ch;

    setlocale(0, ".UTF-8");

    do
    {
        printf("\n Табулирование функции (Вариант 15)\n");
        printf("1 - Y(x) = 2*sin(pi*x)*sin(3*pi*x) - 0.5\n");
        printf("2 - V(x) - кусочная функция\n");
        printf("0 - выход\n");
        printf("Ваш выбор: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Ошибка: нужно ввести число.\n");
            while ((ch = getchar()) != '\n' && ch != EOF);
            if (ch == EOF) return 0;
            choice = -1;
            continue;
        }

        if (choice != 1 && choice != 2 && choice != 0)
        {
            printf("Нет такого пункта меню.\n");
            continue;
        }

        if (choice == 0) {
            printf("Работа программы завершена.\n");
            break;
        }

        printf("\nЧто сделать с функцией %s?\n", (choice == 1) ? "Y(x)" : "V(x)");
        printf("1 - вычислить значение в точке\n");
        printf("2 - таблица значений\n");
        printf("3 - график\n");
        printf("Ваш выбор: ");
        if (scanf("%d", &action) != 1)
        {
            printf("Ошибка: нужно ввести число.\n");
            while ((ch = getchar()) != '\n' && ch != EOF);
            if (ch == EOF) return 0;
            continue;
        }
        if (action < 1 || action > 3)
        {
            printf("Нет такого пункта меню.\n");
            continue;
        }

        // Вычисление в одной точке
        if (action == 1)
        {
            printf("Введите x: ");
            if (scanf("%lf", &x) != 1)
            {
                printf("Ошибка: нужно ввести число.\n");
                while ((ch = getchar()) != '\n' && ch != EOF);
                if (ch == EOF) return 0;
                continue;
            }
            if (!isfinite(x))
            {
                printf("Ошибка: x должен быть конечным числом.\n");
                continue;
            }

            if (!checkOdz(choice, x))
                printf("%s не определена в точке x = %g\n", (choice == 1) ? "Y(x)" : "V(x)", x);
            else if (!checkLimit(choice, x))
                printf("Значение %s в точке x = %g не помещается в double (переполнение)\n", (choice == 1) ? "Y(x)" : "V(x)", x);
            else
                printf("%s = %.6f при x = %g\n", (choice == 1) ? "Y(x)" : "V(x)", getFuncValue(choice, x), x);
            continue;
        }

        // Настройка интервала
        printf("Тип промежутка:\n");
        printf("1 - отрезок      [xmin; xmax]\n");
        printf("2 - интервал     (xmin; xmax)\n");
        printf("3 - полуинтервал [xmin; xmax)\n");
        printf("4 - полуинтервал (xmin; xmax]\n");
        printf("Ваш выбор: ");
        if (scanf("%d", &type) != 1)
        {
            printf("Ошибка: нужно ввести число.\n");
            while ((ch = getchar()) != '\n' && ch != EOF);
            if (ch == EOF) return 0;
            continue;
        }
        if (type < 1 || type > 4)
        {
            printf("Нет такого типа промежутка.\n");
            continue;
        }

        printf("Введите начало и конец промежутка (xmin xmax): ");
        if (scanf("%lf %lf", &xmin, &xmax) != 2)
        {
            printf("Ошибка: нужно ввести два числа.\n");
            while ((ch = getchar()) != '\n' && ch != EOF);
            if (ch == EOF) return 0;
            continue;
        }
        printf("Введите шаг табуляции dx: ");
        if (scanf("%lf", &dx) != 1)
        {
            printf("Ошибка: нужно ввести число.\n");
            while ((ch = getchar()) != '\n' && ch != EOF);
            if (ch == EOF) return 0;
            continue;
        }

        if (!isfinite(xmin) || !isfinite(xmax) || !isfinite(dx))
        {
            printf("Ошибка: xmin, xmax и dx должны быть конечными числами.\n");
            continue;
        }
        if (xmin >= xmax)
        {
            printf("Ошибка: xmin должен быть меньше xmax.\n");
            continue;
        }
        if (dx <= 0.0)
        {
            printf("Ошибка: шаг должен быть больше нуля.\n");
            continue;
        }

        n = calcPointsCount(xmin, xmax, dx);
        if (n > MAX_POINTS)
        {
            printf("Слишком много точек (больше %d). Увеличьте шаг.\n", MAX_POINTS);
            continue;
        }

        i_first = getStartIdx(type);
        i_last = getEndIdx(type, xmin, xmax, dx, n);
        if (i_first > i_last)
        {
            printf("На этом промежутке с таким шагом нет ни одной точки. Уменьшите шаг.\n");
            continue;
        }

        // Вывод таблицы
        if (action == 2)
        {
            printf("\n  Таблица значений функции %s\n", (choice == 1) ? "Y(x)" : "V(x)");
            printf("+------------+-----------------+\n");
            printf("|      x     |      %s       |\n", (choice == 1) ? "Y(x)" : "V(x)");
            printf("+------------+-----------------+\n");
            for (i = i_first; i <= i_last; i++)
            {
                x = xmin + i * dx;
                if (!checkOdz(choice, x))
                {
                    printf("| %10.4f | %15s |\n", x, "не определена");
                }
                else if (!checkLimit(choice, x))
                {
                    printf("| %10.4f | %15s |\n", x, "переполнение");
                }
                else
                {
                    y = getFuncValue(choice, x);
                    printf("| %10.4f | %15.6f |\n", x, y);
                }
            }
            printf("+------------+-----------------+\n");
        }
        // Вывод графика
        else
        {
            ymin = findMinY(choice, xmin, dx, i_first, i_last);
            ymax = findMaxY(choice, xmin, dx, i_first, i_last);
            if (ymin > ymax)
            {
                printf("Функцию нельзя вычислить ни в одной точке промежутка.\n");
                continue;
            }

            axis_col = getAxisCol(ymin, ymax, GRAPH_WIDTH);

            printf("\n  График %s (ось x - вниз, ось y - вправо)\n", (choice == 1) ? "Y(x)" : "V(x)");
            printf("  y от %.4f до %.4f, '|' - линия y = 0\n", ymin, ymax);
            printf("  пустая строка - функция не определена или переполнение\n\n");

            for (i = i_first; i <= i_last; i++)
            {
                x = xmin + i * dx;
                if (canCalculate(choice, x))
                    point_col = convertToGraphCol(getFuncValue(choice, x), ymin, ymax, GRAPH_WIDTH);
                else
                    point_col = -1;

                printf("%10.4f :", x);
                for (col = 0; col < GRAPH_WIDTH; col++)
                    putchar(getSymbol(col, point_col, axis_col));
                printf("\n");
            }
        }

    } while (choice != 0);

    return 0;
}

double calcFuncY(double x)
{
    return 2.0 * sin(PI * x) * sin(3.0 * PI * x) - 0.5;
}

double calcFuncV(double x)
{
    double result;
    if (x < -2.0)
        result = (2.0 / 3.0) * sin(x * x) + log(fabs(x));
    else if (x <= 2.0)
        result = 1.5 * x * x - tan(x);
    else
        result = exp(x + 1.0) + sqrt(x * x * x);
    return result;
}

int checkOdzY(double x)
{
    (void)x;
    return 1; // Y(x) определена везде
}

int checkOdzV(double x)
{
    int ok = 1;
    // Проверяем разрывы тангенса на отрезке [-2; 2]
    if (x >= -2.0 && x <= 2.0)
    {
        if (fabs(x - PI / 2.0) < 1e-6 || fabs(x + PI / 2.0) < 1e-6)
            ok = 0;
    }
    return ok;
}

int checkOdz(int choice, double x)
{
    return (choice == 1) ? checkOdzY(x) : checkOdzV(x);
}

int checkLimitY(double x)
{
    (void)x;
    return 1; // Y(x) ограничена
}

int checkLimitV(double x)
{
    int ok = 1;
    if (x > 2.0)
    {
        if (x + 1.0 > EXP_LIMIT) // e^(x+1) не влезет в double
            ok = 0;
    }
    else if (x >= -2.0 && x <= 2.0)
    {
        if (fabs(cos(x)) < 1e-12) // защита от деления на 0 в tan()
            ok = 0;
    }
    return ok;
}

int checkLimit(int choice, double x)
{
    return (choice == 1) ? checkLimitY(x) : checkLimitV(x);
}

int canCalculate(int choice, double x)
{
    int ok = 0;
    if (checkOdz(choice, x))
        ok = checkLimit(choice, x);
    return ok;
}

double getFuncValue(int choice, double x)
{
    double result;
    if (choice == 1)
        result = calcFuncY(x);
    else
        result = calcFuncV(x);
    return result;
}

int calcPointsCount(double xmin, double xmax, double dx)
{
    double steps;
    int n;
    steps = (xmax - xmin) / dx + EPS;
    if (!isfinite(steps) || steps >= MAX_POINTS)
        n = MAX_POINTS + 1;
    else
        n = (int)steps + 1;
    return n;
}

int getStartIdx(int type)
{
    return (type == 2 || type == 4) ? 1 : 0;
}

int getEndIdx(int type, double xmin, double xmax, double dx, int n)
{
    int last = n - 1;
    if ((type == 2 || type == 3) && fabs(xmin + (n - 1) * dx - xmax) < dx * 1e-6)
        last = n - 2;
    return last;
}

double findMinY(int choice, double xmin, double dx, int i_first, int i_last)
{
    double min = DBL_MAX;
    double x, y;
    int i;
    for (i = i_first; i <= i_last; i++)
    {
        x = xmin + i * dx;
        if (canCalculate(choice, x))
        {
            y = getFuncValue(choice, x);
            if (y < min)
                min = y;
        }
    }
    return min;
}

double findMaxY(int choice, double xmin, double dx, int i_first, int i_last)
{
    double max = -DBL_MAX;
    double x, y;
    int i;
    for (i = i_first; i <= i_last; i++)
    {
        x = xmin + i * dx;
        if (canCalculate(choice, x))
        {
            y = getFuncValue(choice, x);
            if (y > max)
                max = y;
        }
    }
    return max;
}

int convertToGraphCol(double y, double ymin, double ymax, int width)
{
    int col;
    if (ymax * 0.5 - ymin * 0.5 < EPS)
        col = width / 2;
    else
        col = (int)((y * 0.5 - ymin * 0.5) / (ymax * 0.5 - ymin * 0.5) * (width - 1) + 0.5);
    return col;
}

int getAxisCol(double ymin, double ymax, int width)
{
    int col;
    if (ymin > 0.0 || ymax < 0.0)
        col = -1;
    else
        col = convertToGraphCol(0.0, ymin, ymax, width);
    return col;
}

char getSymbol(int col, int point_col, int axis_col)
{
    char c;
    if (col == point_col)
        c = '*';
    else if (col == axis_col)
        c = '|';
    else
        c = ' ';
    return c;
}