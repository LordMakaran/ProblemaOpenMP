#include <iostream>
#include <iomanip>
#include <omp.h>

int main() {
    int N = 1000000000;

    double sum = 0.0;

#pragma omp parallel for reduction(+:sum)
    for (int i = 0; i < N; ++i) {
        double x = (i + 0.5) / static_cast<double>(N);
        sum += 4.0 / (1.0 + x * x);
    }

    double pi = sum / static_cast<double>(N);

    std::cout << std::fixed << std::setprecision(8) << pi << std::endl;
    return 0;
}