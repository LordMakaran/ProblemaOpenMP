#include <iostream>
#include <omp.h>

int main() {
    int k = 4;
    int N = 10;

    long long total = 0;

#pragma omp parallel num_threads(k) reduction(+:total)
    {
        long long local = 0;
        int tid = omp_get_thread_num();

#pragma omp for schedule (static) 
//#pragma omp for schedule (static, 1) 
//#pragma omp for schedule (static, 2) 
//#pragma omp for schedule (dynamic) 
//#pragma omp for schedule (dynamic, 2) 
//#pragma omp for schedule (guided) 
//#pragma omp for schedule (guided, 2) 
        for (int i = 1; i <= N; ++i) {
#pragma omp critical
            {
                std::cout << "[" << tid
                    << "]: calculation of the iteration number "
                    << i << "." << std::endl;
            }

            local += i;
            total += i;
        }

#pragma omp critical
        {
            std::cout << "[" << tid << "]: Sum = " << local << std::endl;
        }
    }

    std::cout << "Sum = " << total << std::endl;
    return 0;
}