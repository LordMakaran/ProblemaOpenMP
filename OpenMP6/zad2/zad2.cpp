#include <iostream>
#include <omp.h>
#include <windows.h>

int main() {
    setlocale(LC_ALL, "Russian");
#pragma omp parallel
    {
        int tid = omp_get_thread_num();

        if (tid == 0) {
#pragma omp critical (Section_A)
            {
                std::cout << "Нить 0 вошла в критическую секцию A...\n";
                Sleep(2000); // Имитация работы
                std::cout << "Нить 0 вышла из секции A.\n";
            }
        }
        else if (tid == 1) {
#pragma omp critical (Section_B)
            {
                std::cout << "Нить 1 вошла в критическую секцию B...\n";
                Sleep(2000);
                std::cout << "Нить 1 вышла из секции B.\n";
            }
        }
    }
    return 0;
}