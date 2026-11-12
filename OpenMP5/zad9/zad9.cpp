#include <iostream>
#include <omp.h>

int main() {
    int n;
    std::cin >> n;

    double A[10][10], B[10][10], C[10][10];

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            std::cin >> A[i][j];
        }
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            std::cin >> B[i][j];
        }
    }

#pragma omp parallel for
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            double s = 0.0;
            for (int k = 0; k < n; ++k) {
                s += A[i][k] * B[k][j];
            }
            C[i][j] = s;
        }
    }

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (j > 0) {
                std::cout << " ";
            }
            std::cout << C[i][j];
        }
        std::cout << std::endl;
    }

    return 0;
}