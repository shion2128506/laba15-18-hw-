#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <time.h>

#define N 20
#define M 10

typedef struct 
{
    char surname[50], position[50];
    int d, m, y, term;
    double salary;
} Worker;

void task1();
void task2();
void task3();
int  toJDN(int d, int m, int y);

int main() 
{
    setlocale(LC_ALL, "RUS");
    task1(); task2(); task3();
    return 0;
}

void task1() 
{
    int a[N][M], i, j;
    long sum = 0;
    srand((unsigned)time(NULL));
    printf("\n=== Задание 1 ===\n");
    for (i = 0; i < N; i++)
        for (j = 0; j < M; j++) 
        {
            a[i][j] = rand() % 4 + 2;
            sum += a[i][j];
        }
    printf("Средняя оценка по классу = %.3f\n", (double)sum / (N * M));
}

void task2() 
{
    int h, i, a[100], b[100], c[100], d[200], k = 0;
    printf("\n=== Задание 2 ===\nВведите h > ");
    scanf("%d", &h);
    for (i = 0; i < h; i++)
    {
        printf("a b c > ");
        scanf("%d %d %d", &a[i], &b[i], &c[i]);
    }
    for (i = 0; i < h; i++) 
    {
        d[k++] = a[i] > b[i] ? a[i] : b[i];
        d[k++] = c[i] < b[i] ? c[i] : b[i];
    }
    printf("d: ");
    for (i = 0; i < k; i++) printf("%d ", d[i]);
    printf("\n");
}

int toJDN(int d, int m, int y) 
{
    int a = (14 - m) / 12;
    y += 4800 - a;
    m += 12 * a - 3;
    return d + (153 * m + 2) / 5 + 365 * y + y / 4 - y / 100 + y / 400 - 32045;
}

void task3() 
{
    Worker w[N];
    int n, i;
    printf("\n=== Задание 3 ===\nСколько работников? > ");
    scanf("%d", &n);
    for (i = 0; i < n; i++) 
    {
        printf("Фамилия Должность d m y срок оклад > ");
        scanf("%49s %49s %d %d %d %d %lf",
            w[i].surname, w[i].position,
            &w[i].d, &w[i].m, &w[i].y, &w[i].term, &w[i].salary);
    }
    time_t t = time(NULL);
    struct tm* now = localtime(&t);
    int today = toJDN(now->tm_mday, now->tm_mon + 1, now->tm_year + 1900);
    printf("Контракт истекает <= 5 дней:\n");
    for (i = 0; i < n; i++) 
    {
        int left = toJDN(w[i].d, w[i].m, w[i].y) + w[i].term - today;
        if (left >= 0 && left <= 5)
            printf("%s (%s), осталось %d дн., оклад %.2f\n",
                w[i].surname, w[i].position, left, w[i].salary);
    }
}