/* ЛР 3, частина 1. Дослідження функції. Варіант 19.
   f(x) = (x + 100)*sin(x/5) - 5*(x - 10) - 2100 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

double math_function(double x);
double derivative(double x);
void print_function_table(double x1, double delta, unsigned int N);
void print_derivative_table(double x1, double delta, unsigned int N);
double read_double(const char *message);

int main(void)
{
    double x1, x2, delta;
    unsigned int N;
    int var;

    do {
        var = (int) read_double("Oberit variant 1 abo 2: ");
    } while (var != 1 && var != 2);

    /* валідація: X2 має бути більше X1 */
    do {
        x1 = read_double("Vvedit pochatkove znachennia X1 = ");
        x2 = read_double("Vvedit kintseve znachennia X2 = ");
    } while (x2 <= x1);

    if (var == 1) {
        double value;
        do {
            value = read_double("Vvedit kilkist tochok N (2...1000) = ");
        } while (value < 2 || value > 1000);
        N = (unsigned int) value;
        delta = (x2 - x1) / (N - 1);
    } else {
        do {
            delta = read_double("Vvedit krok delta = ");
        } while (delta <= 0 || delta > x2 - x1 || (x2 - x1) / delta > 1000);
        N = (unsigned int) ((x2 - x1) / delta + 1e-9) + 1;
    }

    printf("\nVkhidni dani: X1 = %.3f, X2 = %.3f, N = %u, delta = %.3f\n",
           x1, x2, N, delta);
    print_function_table(x1, delta, N);
    print_derivative_table(x1, delta, N);
    return 0;
}

/* функція за варіантом */
double math_function(double x)
{
    return (x + 100) * sin(x / 5) - 5 * (x - 10) - 2100;
}

/* чисельна похідна (права різниця) */
double derivative(double x)
{
    double h = 1e-6;
    return (math_function(x + h) - math_function(x)) / h;
}

void print_function_table(double x1, double delta, unsigned int N)
{
    unsigned int i;
    double x;
    printf("\nTablytsia funktsii:\n");
    printf("+-------+--------------+----------------+\n");
    printf("| nomer |      x       |      f(x)      |\n");
    printf("+-------+--------------+----------------+\n");
    for (i = 0; i < N; i++) {
        x = x1 + i * delta;
        printf("| %5u | %12.3f | %14.4f |\n", i + 1, x, math_function(x));
    }
    printf("+-------+--------------+----------------+\n");
}

void print_derivative_table(double x1, double delta, unsigned int N)
{
    unsigned int i;
    double x;
    printf("\nTablytsia pokhidnoi:\n");
    printf("+-------+--------------+----------------+\n");
    printf("| nomer |      x       |    df(x)/dx    |\n");
    printf("+-------+--------------+----------------+\n");
    for (i = 0; i < N; i++) {
        x = x1 + i * delta;
        printf("| %5u | %12.3f | %14.4f |\n", i + 1, x, derivative(x));
    }
    printf("+-------+--------------+----------------+\n");
}

/* введення числа з перевіркою */
double read_double(const char *message)
{
    double value;
    int result;
    while (1) {
        printf("%s", message);
        result = scanf("%lf", &value);
        if (result == 1)
            return value;
        if (result == EOF)
            exit(0);
        printf("Pomylka vvedennia!\n");
        scanf("%*[^\n]");
    }
}
