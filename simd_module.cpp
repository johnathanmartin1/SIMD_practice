
#include<iostream>
#include<immintrin.h>
void testaddfunction(double* c, const double* a, const double* b, const int* vector_size)
{
    for (int i = 0; i < *vector_size; i += 4)
    {
        __m256d vec1 = _mm256_loadu_pd(a + i);
        __m256d vec2 = _mm256_loadu_pd(b + i);
        __m256d result = _mm256_add_pd(vec1, vec2);
        _mm256_store_pd(c + i, result);
    }
}