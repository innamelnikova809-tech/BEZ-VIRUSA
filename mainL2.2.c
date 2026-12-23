#include <stdio.h> // підключаємо стандартну бібліотеку вводу-виводу
#include <stdlib.h> // підключаємо бібліотеку для системних функцій
#include <math.h> // підключаємо математичну бібліотеку (sqrt, fabs)

double f_val(double x); // прототип підінтегральної функції
double simp_rule(double a, double b, unsigned int n); // прототип методу Сімпсона
double rect_right(double a, double b, unsigned int n); // прототип методу правих прямокутників
double rect_left(double a, double b, unsigned int n); // прототип методу лівих прямокутників
double trap_rule(double a, double b, unsigned int n); // прототип методу трапецій
double eval_integral(int mode, double a, double b, unsigned int n); // прототип функції вибору методу

int main(void) // головна функція програми
{
    double start_x, end_x, eps_val; // ліва межа, права межа, похибка
    unsigned int n_init, n_curr, iter_cnt; // початкове n, поточне N, лічильник кроків
    double res_n, res_1, res_2, err_delta; // значення інтегралів і різниця
    int method_choice; // вибір методу обчислення

    while(1) // нескінченний цикл для повторного запуску
    {
        do // цикл перевірки меж інтегрування
        {
            printf("Vvedit livu mezhu a: "); // запит лівої межі
            scanf("%lf", &start_x); // зчитуємо ліву межу
            printf("Vvedit pravu mezhu b (b > a): "); // запит правої межі
            scanf("%lf", &end_x); // зчитуємо праву межу
            if(start_x >= end_x) // перевіряємо, чи ліва межа менша за праву
            {
                printf("Pomylka: potribno a < b.\n"); // повідомлення про помилку
            }
        } while(start_x >= end_x); // повторюємо, поки межі некоректні

        do // цикл перевірки кількості проміжків
        {
            printf("Vvedit kilkist promizhkiv n (n > 0): "); // запит n
            scanf("%u", &n_init); // зчитуємо n
        } while(n_init == 0); // не дозволяємо нуль

        do // цикл перевірки похибки
        {
            printf("Vvedit pokhybku eps (0.00001 <= eps <= 0.001): "); // запит eps
            scanf("%lf", &eps_val); // зчитуємо eps
        } while(eps_val < 0.00001 || eps_val > 0.001); // перевірка допустимих меж eps

        do // цикл вибору методу
        {
            printf("\nOberit metod obchyslennia:\n"); // заголовок меню
            printf("  1. Metod Simpsona\n"); // варіант 1 (Сімпсона)
            printf("  2. Metod pravykh priamokutnykiv\n"); // варіант 2 (праві прямокутники)
            printf("  3. Metod livykh priamokutnykiv\n"); // варіант 3 (ліві прямокутники)
            printf("  4. Metod trapetsii\n"); // варіант 4 (трапеції)
            scanf("%d", &method_choice); // зчитуємо вибір
        } while(method_choice < 1 || method_choice > 4); // перевірка номера методу

        if(method_choice == 1 && n_init % 2 != 0) // для Сімпсона (тепер 1) потрібне парне n
        {
            do // цикл повторного введення n
            {
                printf("Dlia Simpsona n maie buty parnym. Vvedit n shche raz: "); // підказка
                scanf("%u", &n_init); // зчитуємо нове n
            } while(n_init == 0 || n_init % 2 != 0); // поки не стане парним і ненульовим
        }

        res_n = eval_integral(method_choice, start_x, end_x, n_init); // рахуємо інтеграл при заданому n

        n_curr = 2; // початкове N для підбору
        iter_cnt = 1; // перший крок підбору
        res_1 = eval_integral(method_choice, start_x, end_x, n_curr); // I1 при N
        res_2 = eval_integral(method_choice, start_x, end_x, n_curr + 2); // I2 при N + 2
        err_delta = fabs(res_1 - res_2); // модуль різниці |I1 - I2|

        while(err_delta > eps_val) // крутимо, поки різниця більша за eps
        {
            n_curr = n_curr + 2; // збільшуємо N на 2
            res_1 = eval_integral(method_choice, start_x, end_x, n_curr); // нове I1
            res_2 = eval_integral(method_choice, start_x, end_x, n_curr + 2); // нове I2
            err_delta = fabs(res_1 - res_2); // оновлюємо дельту
            iter_cnt = iter_cnt + 1; // рахуємо ітерацію
        }

        printf("\nRezultaty (variant 19)\n"); // заголовок виводу
        printf("Mezhi intehruvannia: [%.2lf; %.2lf]\n", start_x, end_x); // межі інтегрування
        printf("Zadana pokhybka eps: %.6lf\n", eps_val); // задана похибка
        printf("Pochatkove N: 2\n"); // початкове N
        printf("Kintseve N: %u (krokiv: %u)\n", n_curr + 2, iter_cnt); // кінцеве N і кроки
        printf("I  (pry n = %u) = %.8lf\n", n_init, res_n); // результат для n
        printf("I1 (pry N = %u) = %.8lf\n", n_curr, res_1); // результат I1
        printf("I2 (pry N = %u) = %.8lf\n", n_curr + 2, res_2); // результат I2
        printf("Delta = |I1 - I2| = %.8lf\n\n", err_delta); // похибка Delta
    }

    return 0; // завершення програми
}

double eval_integral(int mode, double a, double b, unsigned int n) // виклик потрібного методу
{
    switch(mode) // перевіряємо код методу
    {
        case 1: return simp_rule(a, b, n); // 1. Сімпсон
        case 2: return rect_right(a, b, n); // 2. праві прямокутники
        case 3: return rect_left(a, b, n); // 3. ліві прямокутники
        case 4: return trap_rule(a, b, n); // 4. трапеції
        default: return 0.0; // запасне повернення
    }
}

double f_val(double x) // функція варіанту 19: (x/2)*sqrt(x^2-1)
{
    double rad = x * x - 1.0; // підкореневий вираз
    if(rad < 0.0) // захист від від'ємного значення під коренем
    {
        rad = 0.0; // обнуляємо підкореневий вираз
    }
    return 0.5 * x * sqrt(rad); // повертаємо значення f(x)
}

double simp_rule(double a, double b, unsigned int n) // метод Сімпсона
{
    double step, acc, pt; // крок, сума, поточний x
    unsigned int i; // індекс циклу
    if(n % 2 != 0) // якщо кількість відрізків непарна
    {
        n = n + 1; // робимо парною
    }
    step = (b - a) / n; // ширина кроку h
    acc = f_val(a) + f_val(b); // крайові значення функції
    for(i = 1; i < n; i++) // цикл по внутрішніх точках
    {
        pt = a + i * step; // координата точки
        if(i % 2 == 0) // парний індекс
        {
            acc = acc + 2.0 * f_val(pt); // ваговий коефіцієнт 2
        }
        else // непарний індекс
        {
            acc = acc + 4.0 * f_val(pt); // ваговий коефіцієнт 4
        }
    }
    return (step / 3.0) * acc; // підсумкова формула Сімпсона
}

double rect_right(double a, double b, unsigned int n) // метод правих прямокутників
{
    double step = (b - a) / n; // ширина кроку h
    double acc = 0.0; // накопичувач суми
    unsigned int i; // індекс циклу
    for(i = 1; i <= n; i++) // прохід по правих точках
    {
        acc = acc + f_val(a + i * step); // додаємо f(x_i)
    }
    return acc * step; // множимо на h
} //

double rect_left(double a, double b, unsigned int n) // метод лівих прямокутників
{
    double step = (b - a) / n; // ширина кроку h
    double acc = 0.0; // накопичувач суми
    unsigned int i; // індекс циклу
    for(i = 0; i < n; i++) // прохід по лівих точках
    {
        acc = acc + f_val(a + i * step); // додаємо f(x_i)
    }
    return acc * step; // множимо на h
}

double trap_rule(double a, double b, unsigned int n) // метод трапецій
{
    double step = (b - a) / n; // ширина кроку h
    double mid_sum = 0.0; // сума внутрішніх значень
    unsigned int i; // індекс циклу
    for(i = 1; i < n; i++) // прохід по внутрішніх вузлах
    {
        mid_sum = mid_sum + f_val(a + i * step); // додаємо f(x_i)
    }
    return (step / 2.0) * (f_val(a) + f_val(b) + 2.0 * mid_sum); // підсумкова формула трапецій
}
