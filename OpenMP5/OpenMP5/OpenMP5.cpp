#include <iostream>
#include <omp.h>

int main() {
    int k, N;
    std::cin >> k >> N;

    long long total = 0;

#pragma omp parallel num_threads(k) reduction(+:total)
    {
        long long local = 0;
        int tid = omp_get_thread_num();

#pragma omp for
        for (int i = 1; i <= N; ++i) {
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