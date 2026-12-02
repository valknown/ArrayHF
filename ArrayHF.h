#ifndef ARRAY_HF
#define ARRAY_HF

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

/* double */
double* fulldouble_array(double* ptr_array, int n);
int putdouble_array(double* ptr_array, int n);
double* calc_elements(double* ptr_array, int n);
double sum_elements(double* ptr_array, int begin, int end);
int find_element(double* ptr_array, int n, double element);
double max_to_k(double* ptr_array, int n, int k);
int delete_k(double* ptr_arr, int size, double A);
double* insert(double* ptr_arr, int* size, int index, double num);

/* int*/
int* fullint_array(int* ptrarr, int n);
int putint_array(int* ptrarr, int n);

/* квадратные матрицы */
void trans(int N, int s[], int d[]);
void init(int N, int m[]);
void print(int N, int m[]);

/* сортировки */
void sort_bubble(int* ptrarr, int n);
void sort_kokteil(int* ptrarr, int n);
void sort_select(int* ptrarr, int n);
void sort_insert(int* ptrarr, int n);
void sort_shell_gaps(int* ptrarr, int n, const int* gaps, int gaps_count);
void sort_shell(int* ptrarr, int n);

/* add more func here */

#endif