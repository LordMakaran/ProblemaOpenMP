#include <iostream>
#include <omp.h>

int main() {
    setlocale(LC_ALL, "Russian");
    int counter_atomic = 0;
    int counter_critical = 0;

#pragma omp parallel for
    for (int i = 0; i < 100000; i++) {
        // 1. Использование atomic (быстро, для одной операции)
#pragma omp atomic
        counter_atomic++;

        // 2. Использование critical (медленнее, для блока кода)
#pragma omp critical
        {
            // Здесь можно делать что угодно, не только инкремент
            counter_critical = counter_critical + 1;
        }
    }

    std::cout << "Atomic: " << counter_atomic << "\n";
    std::cout << "Critical: " << counter_critical << "\n";
    return 0;
}