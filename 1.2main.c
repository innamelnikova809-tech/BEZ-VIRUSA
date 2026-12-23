
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define L1 11                   // Ширина 1 стовпця
#define L2 28                   // Ширина 2 стовпця
#define L3 28                   // Ширина 3 стовпця
#define iter 10                  // Кількість рядків

double func(double x);
void stars(void);

int main()                      // Головна функція програми, точка входу
{
    double x1, x2, delta;       // Початкове (x1) та кінцеве (x2) значення аргументу
    unsigned int n;             // Кількість точок у таблиці
    int var;

    do {
        printf("oberit variant 1 abo 2:\n");
        if (scanf("%d", &var) != 1) {
            while (getchar() != '\n');
            var = 0;
        }
        if (var != 1 && var != 2) {
            printf("oberit inshyy variant. 1 abo 2\n");
        }
    } while (var != 1 && var != 2);

    if (var == 1) {
        printf("\nX1 = ");
        scanf("%lf", &x1);
        printf("\nX2 = ");
        scanf("%lf", &x2);
        printf("\nN = ");
        scanf("%u", &n);
        delta = (x2 - x1) / (n - 1);
    } else if (var == 2) {
        printf("\n X1= ");
        scanf("%lf", &x1);
        printf("\n X2= ");
        scanf("%lf", &x2);
        printf("\n delta: ");
        scanf("%lf", &delta);
        n = (unsigned int)((x2 - x1) / delta) + 1;
    }


    printf("x1 = %.2lf\tx2 = %.2lf\tdelta = %.4lf\tn = %u\n", x1, x2, delta, n);

    stars();
    printf("|%-11s|%28s|%28s|\n", "N", "X", "F(X)");
    stars();
    printf("+-----------+----------------------------+----------------------------+\n");

    double prev_y = func(x1);
    for (unsigned int i = 0; i < n; i++) {
        double x = x1 + i * delta;
        double y = func(x);

        printf("|%-11u|%28.4lf|%28.4lf|\n", i + 1, x, y);
        printf("+-----------+----------------------------+----------------------------+\n");


        if (i > 0 && ((prev_y < 0.0 && y > 0.0) || (prev_y > 0.0 && y < 0.0))) {
            printf("  >> Sign change on [%.4lf; %.4lf]\n", x - delta, x);
        }
        prev_y = y;

        if (((i + 1) % 10 == 0) && (i + 1 < n)) {
            printf("Row %u printed (press Enter to continue)...\n", i + 1);
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
        }
    }

    return 0;
}

void stars(void) {
    for (int k = 0; k < L1 + L2 + L3 + 4; k++) putchar('*');
    putchar('\n');
}

double func(double x) {
    return (x + 100.0) * sin(x / 5.0) - 5.0 * (x - 10.0) - 2100.0;
}
