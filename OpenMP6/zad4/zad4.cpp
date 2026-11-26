#include <iostream>
#include <omp.h>

int main() {
    setlocale(LC_ALL, "Russian");
    omp_lock_t lock;
    omp_init_lock(&lock);
    int count = 0;
    int total_threads = 0;

#pragma omp parallel shared(count, total_threads)
    {
#pragma omp single
        total_threads = omp_get_num_threads();

        std::cout << "Нить " << omp_get_thread_num() << " ДО барьера\n";

        // --- МОДЕЛЬ БАРЬЕРА ---
        omp_set_lock(&lock);
        count++;
        omp_unset_lock(&lock);

        bool wait = true;
        while (wait) {
            omp_set_lock(&lock);
            if (count == total_threads) {
                wait = false; // Все нити дошли
            }
            omp_unset_lock(&lock);
        }

        // --- МОДЕЛЬ КРИТИЧЕСКОЙ СЕКЦИИ ---
        omp_set_lock(&lock);
        // Этот код выполняется строго по одной нити за раз
        std::cout << "Нить " << omp_get_thread_num() << " ПОСЛЕ барьера (в критической секции)\n";
        omp_unset_lock(&lock);
    }

    omp_destroy_lock(&lock);
    return 0;
}