#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

double eval_fn(double val);
void solve_chord(double left, double right, double tol, int iter_limit, int trace);
void solve_bisection(double left, double right, double tol, int iter_limit, int trace);
int prompt_limit_action(int *iter_limit, int delta, int *no_limit, double curr_x, int step_num);

int main(void)
{
    int algo, trace, iter_limit;
    double left, right, tol;

    while(1)
    {
        double f_left, f_right;

        do
        {
            printf("Vvedit livu mezhu a: ");
            scanf("%lf", &left);
            printf("Vvedit pravu mezhu b: ");
            scanf("%lf", &right);

            if(left >= right)
            {
                printf("Pomylka: a maie buty menshe za b.\n");
                continue;
            }

            f_left = eval_fn(left);
            f_right = eval_fn(right);

            if(f_left * f_right >= 0.0)
            {
                printf("Pomylka: f(a) i f(b) maiut maty rizni znaky! (f(a)=%.4lf, f(b)=%.4lf)\n", f_left, f_right);
            }
        } while(left >= right || f_left * f_right >= 0.0);

        printf("Oberit metod:\n");
        printf("  1. Metod khord\n");
        printf("  2. Metod polovynnoho dilennia\n");
        printf("  0. Vykhid\n");
        printf("Vash vybir: ");
        scanf("%d", &algo);

        if(algo == 0)
        {
            break;
        }
        if(algo != 1 && algo != 2)
        {
            printf("Nekorektnyi vybir! Sïðîáóite shche raz.\n");
            continue;
        }

        printf("Vvedit tochnist eps: ");
        scanf("%lf", &tol);

        printf("Vvedit maksymalnu kilkist iteratsii: ");
        scanf("%d", &iter_limit);

        printf("Rezhym nalhodzhennia (1 - tak, 0 - ni): ");
        scanf("%d", &trace);

        if(algo == 1)
        {
            solve_chord(left, right, tol, iter_limit, trace);
        }
        else
        {
            solve_bisection(left, right, tol, iter_limit, trace);
        }
    }

    return 0;
}

/* Funktsiia dlia variantu 19 z tabl. 1 */
double eval_fn(double val)
{
    return (val + 100.0) * sin(val / 5.0) - 5.0 * (val - 10.0) - 2100.0;
}

int prompt_limit_action(int *iter_limit, int delta, int *no_limit, double curr_x, int step_num)
{
    int opt;
    printf("\n[Limit %d iteratsii] Potochne x = %.10lf, f(x) = %.10e\n", step_num, curr_x, eval_fn(curr_x));
    printf("Oberit diiu:\n");
    printf("  1. Prodovzhyty shche na +%d iteratsii\n", delta);
    printf("  2. Vykonaty do kintsia (bez limitu)\n");
    printf("  3. Zupynyty i vyvesty promizhnyi rezultat\n");
    printf("Vash vybir: ");
    scanf("%d", &opt);

    if(opt == 1)
    {
        *iter_limit = *iter_limit + delta;
        return 1;
    }
    if(opt == 2)
    {
        *no_limit = 1;
        return 1;
    }
    return 0;
}

void solve_chord(double left, double right, double tol, int iter_limit, int trace)
{
    double f_left = eval_fn(left);
    double f_right = eval_fn(right);
    int step_num = 0;
    int delta = iter_limit;
    int no_limit = 0;
    double curr_x = left;
    double prev_x = right;
    double f_curr = f_left;
    double elapsed = 0.0;
    clock_t t_start = clock();

    do
    {
        if(!no_limit && step_num >= iter_limit)
        {
            elapsed += (double)(clock() - t_start) / CLOCKS_PER_SEC;
            if(!prompt_limit_action(&iter_limit, delta, &no_limit, curr_x, step_num))
            {
                printf("\nZupyneno korystuvachem\n");
                printf("Promizhnyi korin x = %.10lf\n", curr_x);
                printf("f(x)               = %.10e\n", eval_fn(curr_x));
                printf("Iteratsii          = %d\n", step_num);
                printf("Chas               = %.6lf s\n", elapsed);
                return;
            }
            t_start = clock();
        }

        prev_x = curr_x;
        curr_x = left - f_left * (right - left) / (f_right - f_left);
        f_curr = eval_fn(curr_x);
        step_num++;

        if(trace)
        {
            printf("Iter. %3d | a=%.6lf b=%.6lf | x=%.8lf | f(x)=%.8e\n", step_num, left, right, curr_x, f_curr);
        }

        if(f_left * f_curr < 0.0)
        {
            right = curr_x;
            f_right = f_curr;
        }
        else
        {
            left = curr_x;
            f_left = f_curr;
        }
    } while(fabs(curr_x - prev_x) > tol && fabs(f_curr) > tol);

    elapsed += (double)(clock() - t_start) / CLOCKS_PER_SEC;

    printf("\nRezultat\n");
    printf("Korin x    = %.10lf\n", curr_x);
    printf("f(x)       = %.10e\n", eval_fn(curr_x));
    printf("Iteratsii  = %d\n", step_num);
    printf("Chas       = %.6lf s\n", elapsed);
}

void solve_bisection(double left, double right, double tol, int iter_limit, int trace)
{
    double f_left = eval_fn(left);
    double f_right = eval_fn(right);
    int step_num = 0;
    int delta = iter_limit;
    int no_limit = 0;
    double curr_x = left;
    double f_curr = f_left;
    double elapsed = 0.0;
    clock_t t_start = clock();

    while(fabs(right - left) > tol)
    {
        if(!no_limit && step_num >= iter_limit)
        {
            elapsed += (double)(clock() - t_start) / CLOCKS_PER_SEC;
            if(!prompt_limit_action(&iter_limit, delta, &no_limit, curr_x, step_num))
            {
                printf("\nZupyneno korystuvachem\n");
                printf("Promizhnyi korin x = %.10lf\n", curr_x);
                printf("f(x)               = %.10e\n", eval_fn(curr_x));
                printf("Iteratsii          = %d\n", step_num);
                printf("Chas               = %.6lf s\n", elapsed);
                return;
            }
            t_start = clock();
        }

        curr_x = 0.5 * (left + right);
        f_curr = eval_fn(curr_x);
        step_num++;

        if(trace)
        {
            printf("Iter. %3d | a=%.6lf b=%.6lf | x=%.8lf | f(x)=%.8e\n", step_num, left, right, curr_x, f_curr);
        }

        if(fabs(f_curr) < tol)
        {
            break;
        }

        if(f_left * f_curr < 0.0)
        {
            right = curr_x;
            f_right = f_curr;
        }
        else
        {
            left = curr_x;
            f_left = f_curr;
        }
    }

    elapsed += (double)(clock() - t_start) / CLOCKS_PER_SEC;

    printf("\nRezultat\n");
    printf("Korin x    = %.10lf\n", curr_x);
    printf("f(x)       = %.10e\n", eval_fn(curr_x));
    printf("Iteratsii  = %d\n", step_num);
    printf("Chas       = %.6lf s\n", elapsed);
}
