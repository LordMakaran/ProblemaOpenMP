#include <iostream>
#include <vector>
#include <omp.h>
#include <clocale> 

int main()
{
    setlocale(LC_ALL, "Russian");
    const int N = 100000;
    std::vector<double> a(N, 1.0);
    std::vector<double> b(N, 2.0);
    double sum = 0.0;

#pragma omp parallel for reduction(+:sum) schedule(static)
    for (int i = 0; i < N; i++) {
        sum += a[i] * b[i];
    }

    std::cout << "Скалярное произведение = " << sum << "\n";
    return 0;
}