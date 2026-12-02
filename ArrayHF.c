#include "ArrayHF.h"

/* Заполнение массива (double*) случайными числами; желательно вызвать srand() перед исполнением! */
double* fulldouble_array(double* ptr_array, int n) {
    for (int i = 0; i < n; i++)
        ptr_array[i] = (rand() % 10001) / 100. - 50.;
    return ptr_array;
}

/* Заполнение массива (int*) случайными числами; желательно вызвать srand() перед исполнением! */
int* fullint_array(int* ptrarr, int n) {
    for (int i = 0; i < n; i++)
        ptrarr[i] = rand() % 2001 - 1000;
    return ptrarr;
}

/* Вывод элементов массива (int*) */
int putint_array(int* ptrarr, int n) {
    for (int i = 0; i < n; i++)
        printf("arr[%d] = %d\n", i, ptrarr[i]);
    return n;
}

/* Вывод элементов массива (double*) */
int putdouble_array(double* ptr_array, int n) {
    for (int i = 0; i < n; i++)
        printf("array[%d] = %8.2f\n", i, ptr_array[i]);
    return n;
}

/* Возведение элементов массива (double*) в квадрат */
double* calc_elements(double* ptr_array, int n) {
    for (int i = 0; i < n; i++)
        ptr_array[i] = ptr_array[i] * ptr_array[i];
    return ptr_array;
}

/* Сумма элементов массива (double*) с индекса begin по индекс end ВКЛЮЧИТЕЛЬНО.
   Вызывающий отвечает за то, чтобы 0 <= begin и end < размер массива.
   Если begin > end, возвращает 0. */
double sum_elements(double* ptr_array, int begin, int end) {
    double sum = 0;
    for (int i = begin; i <= end; i++)
        sum += ptr_array[i];
    return sum;
}

/* Поиск элемента в массиве (double*) с допуском 1e-9.
   Возвращает индекс первого найденного или -1. */
int find_element(double* ptr_array, int n, double element) {
    for (int i = 0; i < n; i++) {
        if (fabs(ptr_array[i] - element) < 1e-9)
            return i;
    }
    return -1;
}

/* Максимум среди первых k элементов массива (double*), то есть индексов 0..k-1.
   Если k > n, берётся весь массив. Если n <= 0 или k <= 0, возвращает 0. */
double max_to_k(double* ptr_array, int n, int k) {
    if (n <= 0 || k <= 0) return 0;
    if (k > n) k = n;
    double max = ptr_array[0];
    for (int i = 1; i < k; i++) {
        if (ptr_array[i] > max)
            max = ptr_array[i];
    }
    return max;
}

/* Транспонирование квадратной матрицы N x N (плоский массив).
   Массивы s и d должны быть разными (на месте не работает). */
void trans(int N, int s[], int d[]) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            d[i * N + j] = s[j * N + i];
}

/* Инициализация квадратной матрицы N x N случайными числами; желательно вызвать srand() перед исполнением! */
void init(int N, int m[]) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            m[i * N + j] = rand() % 21 - 10;
}

/* Вывод элементов квадратной матрицы N x N */
void print(int N, int m[]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            printf("%4d ", m[i * N + j]);
        printf("\n");
    }
}

/* Удаление из массива (double*) всех элементов, которые БОЛЬШЕ A.
   Оставшиеся элементы сдвигаются в начало. Возвращает новый размер
   (память не перераспределяется). */
int delete_k(double* ptr_arr, int size, double A) {
    int n = 0;
    for (int i = 0; i < size; i++) {
        if (ptr_arr[i] <= A)
            ptr_arr[n++] = ptr_arr[i];
    }
    return n;
}

/* Вставка элемента num в массив (double*) на позицию index (0..*size).
   Массив должен быть выделен через malloc/realloc.
   При неверном index или ошибке realloc массив и *size не меняются. */
double* insert(double* ptr_arr, int* size, int index, double num) {
    if (ptr_arr == NULL || size == NULL || index < 0 || index > *size)
        return ptr_arr;

    int size_n = (*size) + 1;
    double* ptr_arr_n = (double*)realloc(ptr_arr, size_n * sizeof(double));

    if (ptr_arr_n == NULL) {
        printf("ошибка realloc\n");
        return ptr_arr;
    }
    ptr_arr = ptr_arr_n;

    for (int i = size_n - 1; i > index; i--)
        ptr_arr[i] = ptr_arr[i - 1];

    ptr_arr[index] = num;
    *size = size_n;

    return ptr_arr;
}

/* Сортировка массива методом пузырька */
void sort_bubble(int* ptrarr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < n - 1 - i; j++) {
            if (ptrarr[j] > ptrarr[j + 1]) {
                int tmp = ptrarr[j];
                ptrarr[j] = ptrarr[j + 1];
                ptrarr[j + 1] = tmp;
                swapped = 1;
            }
        }
        if (!swapped)
            break;
    }
}

/* Сортировка массива методом коктейля (шейкерная) */
void sort_kokteil(int* ptrarr, int n) {
    int left = 0, right = n - 1;
    int swapped = 1;

    while (left < right && swapped) {
        swapped = 0;

        for (int i = left; i < right; i++) {
            if (ptrarr[i] > ptrarr[i + 1]) {
                int tmp = ptrarr[i];
                ptrarr[i] = ptrarr[i + 1];
                ptrarr[i + 1] = tmp;
                swapped = 1;
            }
        }
        right--;

        for (int i = right; i > left; i--) {
            if (ptrarr[i - 1] > ptrarr[i]) {
                int tmp = ptrarr[i];
                ptrarr[i] = ptrarr[i - 1];
                ptrarr[i - 1] = tmp;
                swapped = 1;
            }
        }
        left++;
    }
}

/* Сортировка массива методом выбора */
void sort_select(int* ptrarr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_index = i;
        for (int j = i + 1; j < n; j++) {
            if (ptrarr[j] < ptrarr[min_index])
                min_index = j;
        }
        if (min_index != i) {
            int tmp = ptrarr[i];
            ptrarr[i] = ptrarr[min_index];
            ptrarr[min_index] = tmp;
        }
    }
}

/* Сортировка массива методом вставки */
void sort_insert(int* ptrarr, int n) {
    for (int k = 1; k < n; k++) {
        int key = ptrarr[k];
        int j = k - 1;
        while (j >= 0 && ptrarr[j] > key) {
            ptrarr[j + 1] = ptrarr[j];
            j--;
        }
        ptrarr[j + 1] = key;
    }
}

/* Сортировка массива методом Шелла: gaps - шаги по убыванию, последний шаг должен быть 1 */
void sort_shell_gaps(int* ptrarr, int n, const int* gaps, int gaps_count) {
    for (int g = 0; g < gaps_count; g++) {
        int h = gaps[g];
        for (int i = h; i < n; i++) {
            int key = ptrarr[i];
            int j = i;
            while (j >= h && ptrarr[j - h] > key) {
                ptrarr[j] = ptrarr[j - h];
                j -= h;
            }
            ptrarr[j] = key;
        }
    }
}

/* Сортировка массива методом Шелла (обёртка): шаги Кнута 1, 4, 13, 40, ... (h = 3h + 1),
берутся пока h < n / 3; шаг 1 есть всегда, поэтому массив любой длины сортируется полностью */
void sort_shell(int* ptrarr, int n) {
    int gaps[32];
    int cnt = 0;
    long long h = 1;

    gaps[cnt++] = 1;
    h = 4;
    while (h < n / 3 && cnt < 32) {
        gaps[cnt++] = (int)h;
        h = 3 * h + 1;
    }

    for (int i = 0; i < cnt / 2; i++) {
        int tmp = gaps[i];
        gaps[i] = gaps[cnt - 1 - i];
        gaps[cnt - 1 - i] = tmp;
    }

    sort_shell_gaps(ptrarr, n, gaps, cnt);
}

/* put more functions here */