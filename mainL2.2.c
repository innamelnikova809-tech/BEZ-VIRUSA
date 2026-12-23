#include <stdio.h>
#include <stdlib.h>
#include <math.h>
double f_val(double x);
double simp_rule(double a, double b, unsigned int n); // прототип методу Сімпсона
double rect_right(double a, double b, unsigned int n); // прототип методу правих прямокутників
double rect_left(double a, double b, unsigned int n); // прототип методу лівих прямокутників
double trap_rule(double a, double b, unsigned int n); // прототип методу трапецій
double eval_integral(int mode, double a, double b, unsigned int n);
int main(void)
{
    double start_x, end_x, eps_val;
    unsigned int n_init, n_curr, iter_cnt;
    double res_n, res_1, res_2, err_delta;
    int method_choice;

    while(1)
    {
        do
        {
            printf("Vvedit livu mezhu a: ");
            scanf("%lf", &start_x);
            printf("Vvedit pravu mezhu b (b > a): ");
            scanf("%lf", &end_x);
            if(start_x >= end_x)
            {
                printf("Pomylka: potribno a < b.\n");
            }
        } while(start_x >= end_x);
        do
        {
            printf("Vvedit kilkist promizhkiv n (n > 0): ");
            scanf("%u", &n_init);
        } while(n_init == 0);

        do
        {
            printf("Vvedit pokhybku eps (0.00001 <= eps <= 0.001): ");
            scanf("%lf", &eps_val); // зчитуємо eps
        } while(eps_val < 0.00001 || eps_val > 0.001); // перевірка допустимих меж eps

        do
        {
            printf("\nOberit metod obchyslennia:\n");
            printf("  1. Metod Simpsona\n");
            printf("  2. Metod pravykh priamokutnykiv\n");
            printf("  3. Metod livykh priamokutnykiv\n");
            printf("  4. Metod trapetsii\n");
            scanf("%d", &method_choice);
        } while(method_choice < 1 || method_choice > 4);

        if(method_choice == 1 && n_init % 2 != 0)
        {
            do
            {
                printf("Dlia Simpsona n maie buty parnym. Vvedit n shche raz: "); а
                scanf("%u", &n_init);
            } while(n_init == 0 || n_init % 2 != 0);
        }

        res_n = eval_integral(method_choice, start_x, end_x, n_init);

        n_curr = 2;
        iter_cnt = 1;
        res_1 = eval_integral(method_choice, start_x, end_x, n_curr);
        res_2 = eval_integral(method_choice, start_x, end_x, n_curr + 2);
        err_delta = fabs(res_1 - res_2);
        while(err_delta > eps_val)
        {
            n_curr = n_curr + 2;
            res_1 = eval_integral(method_choice, start_x, end_x, n_curr);
            res_2 = eval_integral(method_choice, start_x, end_x, n_curr + 2);
            err_delta = fabs(res_1 - res_2);
            iter_cnt = iter_cnt + 1;
        }

        printf("\nRezultaty\n");
        printf("Mezhi intehruvannia: [%.2lf; %.2lf]\n", start_x, end_x);
        printf("Zadana pokhybka eps: %.6lf\n", eps_val);
        printf("Pochatkove N: 2\n");
        printf("Kintseve N: %u (krokiv: %u)\n", n_curr + 2, iter_cnt);
        printf("I  (pry n = %u) = %.8lf\n", n_init, res_n);
        printf("I1 (pry N = %u) = %.8lf\n", n_curr, res_1);
        printf("I2 (pry N = %u) = %.8lf\n", n_curr + 2, res_2);
        printf("Delta = |I1 - I2| = %.8lf\n\n", err_delta);
    }

    return 0;
}

double eval_integral(int mode, double a, double b, unsigned int n)
    switch(mode)
    {
        case 1: return simp_rule(a, b, n); // 1. Сімпсон
        case 2: return rect_right(a, b, n); // 2. праві прямокутники
        case 3: return rect_left(a, b, n); // 3. ліві прямокутники
        case 4: return trap_rule(a, b, n); // 4. трапеції
        default: return 0.0; // запасне повернення
    }
}

double f_val(double x) /
{
    double rad = x * x - 1.0;
    if(rad < 0.0)
    {
        rad = 0.0;
    }
    return 0.5 * x * sqrt(rad);
}

double simp_rule(double a, double b, unsigned int n) // метод Сімпсона
{
    double step, acc, pt;
    unsigned int i;
    if(n % 2 != 0)
    {
        n = n + 1;
    }
    step = (b - a) / n; // ширина кроку h
    acc = f_val(a) + f_val(b); // крайові значення функції
    for(i = 1; i < n; i++)
    {
        pt = a + i * step;
        if(i % 2 == 0)
        {
            acc = acc + 2.0 * f_val(pt);
        }
        else
        {
            acc = acc + 4.0 * f_val(pt);
        }
    }
    return (step / 3.0) * acc; // підсумкова формула Сімпсона
}

double rect_right(double a, double b, unsigned int n) // метод правих прямокутників
{
    double step = (b - a) / n;
    double acc = 0.0;
    unsigned int i;
    for(i = 1; i <= n; i++)
    {
        acc = acc + f_val(a + i * step);
    }
    return acc * step;
} //

double rect_left(double a, double b, unsigned int n) // метод лівих прямокутників
{
    double step = (b - a) / n;
    double acc = 0.0;
    unsigned int i;
    for(i = 0; i < n; i++)
    {
        acc = acc + f_val(a + i * step);
    }
    return acc * step;
}

double trap_rule(double a, double b, unsigned int n) // метод трапецій
{
    double step = (b - a) / n; // ширина кроку h
    double mid_sum = 0.0; // сума внутрішніх значень
    unsigned int i; // індекс циклу
    for(i = 1; i < n; i++) // прохід по внутрішніх вузлах
    {
        mid_sum = mid_sum + f_val(a + i * step);
    }
    return (step / 2.0) * (f_val(a) + f_val(b) + 2.0 * mid_sum); // підсумкова формула трапецій
}
