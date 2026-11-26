#include <iostream>
#include <omp.h>

int main() {
    setlocale(LC_ALL, "Russian");
    int data = 0;
    int flag = 0;

#pragma omp parallel shared(data, flag)
    {
        int tid = omp_get_thread_num();

        if (tid == 0) {
            // Поток 0 готовит данные
            data = 100;
#pragma omp flush(data) // Сбрасываем в память до выставления флага
            flag = 1;
#pragma omp flush(flag)
        }
        else if (tid == 1) {
            // Поток 1 ждет флаг
            while (1) {
#pragma omp flush(flag)
                if (flag == 1) {
#pragma omp flush(data) // Узнаем, что данные готовы, сбрасываем кэш
                    break;
                }
            }
            std::cout << "Нить 1 прочитала data = " << data << "\n";
        }
    }
    return 0;
}