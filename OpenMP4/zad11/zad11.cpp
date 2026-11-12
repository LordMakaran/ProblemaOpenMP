#include <iostream>
#include <vector>
#include <limits>
#include <omp.h>
#include <clocale> 

int main()
{
    setlocale(LC_ALL, "Russian");
    const int N = 100000;

    std::vector<double> a(N);

    for (int i = 0; i < N; i++) {
        a[i] = i * 0.5;
    }

    // Инициализируем минимально возможным значением
    double maxval = -std::numeric_limits<double>::max();

#pragma omp parallel
    {
        // Локальный максимум для каждого потока
        double local_max = -std::numeric_limits<double>::max();

#pragma omp for schedule(static)
        for (int i = 0; i < N; i++) {
            if (a[i] > local_max) {
                local_max = a[i];
            }
        }

        // Безопасно обновляем глобальный максимум
#pragma omp critical
        {
            if (local_max > maxval) {
                maxval = local_max;
            }
        }
    }

    std::cout << "Максимальное значение = " << maxval << "\n";
    return 0;
}