
// simd_practice.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <random>
#include <vector>
#include< memory>
#include <chrono>
#include <algorithm>
#include <immintrin.h>

double Mean(std::vector<double>& vector)
{
    double sum{ 0 };

    for (double element : vector)
    {
        sum += element;
    }

    return sum / vector.size();
}

double StDev(std::vector<double>& vector)
{
    double sum{ 0 };
    double average{ Mean(vector) };

    for (double element : vector)
    {
        sum += std::pow(element - average, 2);
    }

    return std::sqrt(sum / vector.size());
}
void add(double* c, const double* a, const double* b,   int vector_size)
{
    for (int i = 0; i < vector_size; i += 4)
    {
        __m256d vec1 = _mm256_loadu_pd(a + i);
        __m256d vec2 = _mm256_loadu_pd(b + i);
        __m256d result = _mm256_add_pd(vec1, vec2);
        _mm256_store_pd(c + i, result);
    }
}

void array_builder(double* array, std::vector<double>& vector) {
    for (int i = 0; i < vector.size(); i++) {
        array[i] = vector[i];
    }
}

double randgen(double mean, double standarddeviation) {
    std::random_device r; //settig a random seed
    std::default_random_engine generator(r()); //random generator form the random seed
    std::normal_distribution<double> distribution(mean, standarddeviation);
    return distribution(generator);
}
int main()
{
      std::unique_ptr<double> mean = std::make_unique<double>(0);
      std::unique_ptr<double> standarddeviation = std::make_unique<double>(1);
      std::unique_ptr<int> vec_size = std::make_unique<int>(2E6);
      std::vector<double> random(*vec_size, 0);
     /* for (double vec : random) {

          vec = distribution(generator);
      }*/

    auto start = std::chrono::high_resolution_clock::now();
    
    std::vector<double> vec1(*vec_size, 2);
    std::vector<double> vec2(*vec_size, 2);
    std::vector<double> vec3(*vec_size);
  
  
    for (int i = 0; i < *vec_size; i++) {
        vec3[i] = vec1[i] + vec2[i];
    }
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;
    std::cout << "Elapsed time to run function: " << elapsed.count() << " seconds\n";
    double sum{};
    for (double vec : vec3) {
        sum += vec;
    }
    std::cout << "Mean = " << sum / vec3.size() << '\n';


    
  
    vec3.clear();
    
 
   
    auto start1 = std::chrono::high_resolution_clock::now();
    
    for (int i = 0; i < *vec_size; i += 4)
    {
        __m128d vec11 = _mm_load_pd(vec1.data() + i);
        __m128d vec21 = _mm_load_pd(vec2.data() + i);
        __m128d result = _mm_add_pd(vec11, vec21);
        _mm_storeu_pd(vec3.data() + i, result);
    }
   
 


   
    auto end1 = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed1 = end1 - start1;
    std::cout << "Elapsed time to run function: " << elapsed1.count() << " seconds\n";
    double sum1{};
    for (int i = 0; i < 2000000;i++) {
        sum1 += vec3[i];
    }
    
    std::cout << "Mean = " << sum1 / *vec_size << '\n';




    std::vector<double> prices(10000, 150);
    std::vector<double> normrand(10000,0);
    for (int i = 0; i < 30; i++) {
        for (int i = 0; i < normrand.size(); i++)
        {
            normrand[i] = randgen(*mean, *standarddeviation);
        }
        for (int i = 0; i < prices.size(); i += 2) {
            __m128d half = _mm_set1_pd(0.5);
            __m128d vol = _mm_set1_pd(0.2);
            __m128d interest = _mm_set1_pd(0.05);
            __m128d timer = _mm_set1_pd(2E-6);
            __m128d rand = _mm_load_pd(normrand.data() + i);
            __m128d curprice = _mm_load_pd(prices.data() + i);


            //__m128d result = _mm_mul_pd(_mm_sub_pd(interest, _mm_mul_pd(half, _mm_mul_pd(vol, vol))), timer);
            __m128d result = _mm_mul_pd(curprice, _mm_exp_pd(_mm_add_pd(
                _mm_mul_pd(_mm_sub_pd(interest, _mm_mul_pd(
                    half, _mm_mul_pd(vol, vol))), timer),
                _mm_mul_pd(_mm_mul_pd(vol, _mm_sqrt_pd(timer)), rand))));
            
            _mm_storeu_pd(prices.data()+i, result);
        }
    }
        std::cout << prices[34] << " "<< prices[456] << " " << prices[278]<<'\n';
        std::cout << StDev(prices);
    return 0;
}


