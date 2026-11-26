#include <iostream>
#include <omp.h>

int main() {
    setlocale(LC_ALL, "Russian");
#pragma omp parallel
    {
        int tid = omp_get_thread_num();

        // Имитация условия, при котором барьер встретят не все
        if (tid % 2 == 0) {
            std::cout << "Нить " << tid << " дошла до барьера и ждет...\n";
#pragma omp barrier
            std::cout << "Нить " << tid << " прошла барьер.\n";
        }
        else {
            std::cout << "Нить " << tid << " НЕ встретила барьер и завершилась.\n";
        }
    }
    return 0;
}