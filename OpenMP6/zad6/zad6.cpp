#include <iostream>
#include <vector>
#include <cmath>
#include <omp.h>
#include <iomanip>
#include <stdexcept>

// Функция для генерации диагонально доминирующей матрицы
// Это гарантирует, что метод Гаусса сработает без деления на ноль
void generateSystem(std::vector<std::vector<double>>& A, std::vector<double>& b, int n) {
    A.assign(n, std::vector<double>(n, 0.0));
    b.assign(n, 0.0);

    // Заполняем матрицу
    for (int i = 0; i < n; ++i) {
        double row_sum = 0.0;
        for (int j = 0; j < n; ++j) {
            if (i != j) {
                A[i][j] = 1.0; // Вне диагонали - единицы
                row_sum += 1.0;
            }
        }
        // На диагонали ставим число, большее суммы остальных (диагональное преобладание)
        A[i][i] = row_sum + 10.0;
        // Задаем такой b, чтобы точным решением был вектор из единиц (x[i] = 1.0)
        b[i] = A[i][i] + row_sum;
    }
}

// ПОСЛЕДОВАТЕЛЬНЫЙ АЛГОРИТМ
std::vector<double> gaussSequential(std::vector<std::vector<double>> a, std::vector<double> b) {
    const int n = static_cast<int>(b.size());

    for (int k = 0; k < n; ++k) {
        // Выбор главного элемента
        int pivot = k;
        double max_val = std::abs(a[k][k]);
        for (int i = k + 1; i < n; ++i) {
            if (std::abs(a[i][k]) > max_val) {
                max_val = std::abs(a[i][k]);
                pivot = i;
            }
        }

        if (pivot != k) {
            std::swap(a[k], a[pivot]);
            std::swap(b[k], b[pivot]);
        }

        // Прямой ход
        for (int i = k + 1; i < n; ++i) {
            const double factor = a[i][k] / a[k][k];
            for (int j = k + 1; j < n; ++j) {
                a[i][j] -= factor * a[k][j];
            }
            b[i] -= factor * b[k];
        }
    }

    // Обратный ход
    std::vector<double> x(n, 0.0);
    for (int i = n - 1; i >= 0; --i) {
        double sum = b[i];
        for (int j = i + 1; j < n; ++j) {
            sum -= a[i][j] * x[j];
        }
        x[i] = sum / a[i][i];
    }
    return x;
}

// ПАРАЛЛЕЛЬНЫЙ АЛГОРИТМ
std::vector<double> gaussParallel(std::vector<std::vector<double>> a, std::vector<double> b) {
    const int n = static_cast<int>(b.size());

    for (int k = 0; k < n; ++k) {
        // ВЫБОР ГЛАВНОГО ЭЛЕМЕНТА (выполняется последовательно, т.к. зависит от предыдущих)
        int pivot = k;
        double max_val = std::abs(a[k][k]);
        for (int i = k + 1; i < n; ++i) {
            if (std::abs(a[i][k]) > max_val) {
                max_val = std::abs(a[i][k]);
                pivot = i;
            }
        }

        if (max_val < 1e-12) throw std::runtime_error("Матрица вырождена");

        if (pivot != k) {
            std::swap(a[k], a[pivot]);
            std::swap(b[k], b[pivot]);
        }

        // ПАРАЛЛЕЛЬНОЕ ОБНОВЛЕНИЕ СТРОК
#pragma omp parallel for schedule(static)
        for (int i = k + 1; i < n; ++i) {
            const double factor = a[i][k] / a[k][k];
            a[i][k] = 0.0;
            for (int j = k + 1; j < n; ++j) {
                a[i][j] -= factor * a[k][j];
            }
            b[i] -= factor * b[k];
        }
    }

    // Обратный ход (зависит от предыдущих вычислений, поэтому последовательный)
    std::vector<double> x(n, 0.0);
    for (int i = n - 1; i >= 0; --i) {
        double sum = b[i];
        for (int j = i + 1; j < n; ++j) {
            sum -= a[i][j] * x[j];
        }
        x[i] = sum / a[i][i];
    }
    return x;
}

int main() {
    setlocale(LC_ALL, "Russian");

    // Размер системы
    const int N = 1000;

    std::vector<std::vector<double>> A;
    std::vector<double> b;
    generateSystem(A, b, N);

    std::cout << "Размер системы: " << N << "x" << N << "\n";
    std::cout << "Доступно потоков: " << omp_get_max_threads() << "\n\n";

    // ЗАМЕР ПОСЛЕДОВАТЕЛЬНОГО ВРЕМЕНИ
    // Передаем копию матрицы, чтобы не испортить оригинал
    double start_seq = omp_get_wtime();
    std::vector<double> x_seq = gaussSequential(A, b);
    double end_seq = omp_get_wtime();
    double time_seq = end_seq - start_seq;

    // ЗАМЕР ПАРАЛЛЕЛЬНОГО ВРЕМЕНИ
    double start_par = omp_get_wtime();
    std::vector<double> x_par = gaussParallel(A, b);
    double end_par = omp_get_wtime();
    double time_par = end_par - start_par;

    // АНАЛИЗ ЭФФЕКТИВНОСТИ
    std::cout << std::fixed << std::setprecision(4);
    std::cout << "Время последовательного выполнения: " << time_seq << " сек.\n";
    std::cout << "Время параллельного выполнения: " << time_par << " сек.\n";

    double speedup = time_seq / time_par;
    std::cout << "Ускорение (Speedup): " << speedup << " раз\n\n";

    //ПРОВЕРКА ПРАВИЛЬНОСТИ (Невязка)
    // Проверяем пару случайных элементов x. По нашей генерации они должны быть равны 1.0
    std::cout << "Проверка правильности решения:\n";
    std::cout << "x[0] = " << x_par[0] << " (Ожидается 1.0000)\n";
    std::cout << "x[" << N / 2 << "] = " << x_par[N / 2] << " (Ожидается 1.0000)\n";
    std::cout << "x[" << N - 1 << "] = " << x_par[N - 1] << " (Ожидается 1.0000)\n";

    return 0;
}