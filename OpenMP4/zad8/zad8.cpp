#include <iostream>
#include <omp.h>
#include <clocale>

int main() {
    setlocale(LC_ALL, "Russian");
    int n = 0; // Общая переменная

#pragma omp parallel
    {
#pragma omp sections
        {
#pragma omp section
            { 

                n = 1; }

#pragma omp section
            {

                n = 2; }

#pragma omp section
            { 

                n = 3; }
        }


    std::cout << "Нить " << omp_get_thread_num()
        << " видит n=" << n << "\n";
    }
}