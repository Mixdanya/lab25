#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

#define K 10
#define N_HIST 1000
#define R_MAX 50

int rand10(int mmax);
double rand_double(double dmin, double dmax);
int* rand10_array(int n, int mmax);
double* rand_double_array(int n, double dm);
void sort_parity_desc(int* arr, int n, int type);
int task1();
int task2();
int task3();
int dz();

int main()
{
    setlocale(LC_ALL, "ru_RU.UTF-8");
    srand(time(NULL));
    task1();
    task2();
    task3();
    dz();
    return 0;
}

int rand10(int mmax)
{
    if (mmax <= 0) return 1;
    return 1 + rand() % mmax;
}

double rand_double(double dmin, double dmax)
{
    double r = (double)rand() / RAND_MAX;
    return dmin + r * (dmax - dmin);
}

int* rand10_array(int n, int mmax)
{
    int* arr = (int*)malloc(n * sizeof(int));
    if (arr == NULL) return NULL;
    for (int i = 0; i < n; i++)
    {
        arr[i] = rand10(mmax);
    }
    return arr;
}

double* rand_double_array(int n, double dm)
{
    double* arr = (double*)malloc(n * sizeof(double));
    if (arr == NULL) return NULL;
    for (int i = 0; i < n; i++)
    {
        arr[i] = rand_double(-dm, dm);
    }
    return arr;
}

void sort_parity_desc(int* arr, int n, int type)
{
    int start = (type == 0) ? 0 : 1;
    int tmp;
    for (int i = start; i < n; i += 2)
    {
        for (int j = i + 2; j < n; j += 2)
        {
            if (arr[j] > arr[i])
            {
                tmp = arr[i];
                arr[i] = arr[j];
                arr[j] = tmp;
            }
        }
    }
}

int task1()
{
    int m = 1 + rand() % 10;
    int k, player, comp;
    const char* names[] = { "", "Камень", "Ножницы", "Бумага" };
    printf("\nЗадание 1\n");
    printf("Угадайте число от 1 до 10: ");
    scanf("%d", &k);
    if (k == m)
        printf("Угадали! Число: %d\n", m);
    else
        printf("Не угадали. Было: %d\n", m);

    printf("\nКамень-Ножницы-Бумага (1 - Камень, 2 - Ножницы, 3 - Бумага): ");
    scanf("%d", &player);
    if (player < 1 || player > 3) return 0;
    comp = rand10(3);
    printf("Вы: %s, компьютер: %s\n", names[player], names[comp]);
    if (player == comp)
        printf("Ничья!\n");
    else if ((player == 1 && comp == 2) || (player == 2 && comp == 3) || (player == 3 && comp == 1))
        printf("Вы победили!\n");
    else
        printf("Победил компьютер!\n");
    return 0;
}

int task2()
{
    int n = 10, mmax = 10;
    double dm = 5.0;
    int* int_arr;
    double* dbl_arr;
    printf("\nЗадание 2\n");
    printf("rand10(%d) = %d\n", mmax, rand10(mmax));
    printf("rand_double(-5, 5) = %.3lf\n", rand_double(-5.0, 5.0));

    int_arr = rand10_array(n, mmax);
    if (int_arr != NULL)
    {
        printf("Массив целых: ");
        for (int i = 0; i < n; i++)
            printf("%d ", int_arr[i]);
        printf("\n");
        free(int_arr);
    }

    dbl_arr = rand_double_array(n, dm);
    if (dbl_arr != NULL)
    {
        printf("Массив вещественных: ");
        for (int i = 0; i < n; i++)
            printf("%.2lf ", dbl_arr[i]);
        printf("\n");
        free(dbl_arr);
    }
    return 0;
}

int task3()
{
    int counter[K + 1] = { 0 };
    int* array;
    int max_cnt = 1, stars;
    printf("\nЗадание 3\n");
    array = rand10_array(N_HIST, K);
    if (array == NULL) return 0;
    for (int i = 0; i < N_HIST; i++)
    {
        if (array[i] >= 1 && array[i] <= K)
            counter[array[i]]++;
    }
    free(array);

    for (int i = 1; i <= K; i++)
    {
        if (counter[i] > max_cnt)
            max_cnt = counter[i];
    }
    for (int i = 1; i <= K; i++)
    {
        stars = (counter[i] * R_MAX) / max_cnt;
        printf("%2d (%4d): ", i, counter[i]);
        for (int j = 0; j < stars; j++)
            putchar('*');
        putchar('\n');
    }
    return 0;
}

int dz()
{
    int n, type;
    int* arr;
    printf("\nДомашнее задание\n");
    printf("Введите размер массива и тип (0 - четные, 1 - нечетные): ");
    scanf("%d %d", &n, &type);
    if (n <= 0 || (type != 0 && type != 1)) return 0;
    arr = rand10_array(n, 50);
    if (arr == NULL) return -1;
    printf("До сортировки: ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");

    sort_parity_desc(arr, n, type);
    printf("После сортировки: ");
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
    free(arr);
    return 0;
}
