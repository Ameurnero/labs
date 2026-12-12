#include <iostream>
#include <clocale>

int main() {
    std::setlocale(LC_ALL, "ru_RU.UTF-8");

    int matrix[10][10];

    std::cout << "Введите 100 целых чисел для матрицы 10x10:\n";

    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 10; ++j) {
            
            if (!(std::cin >> matrix[i][j])) {
                std::cerr << "Ошибка! Введено не целое число на позиции [" 
                          << i << "][" << j << "].\n";
                return 1; 
            }
        }
    }

    
    char extra;
    if (std::cin >> extra) {
        std::cerr << "Ошибка! Введены лишние символы или некорректные данные.\n";
        return 1;
    }

    std::cout << "\nЛокальные минимумы (значение и координаты [строка][столбец]):\n";

    bool foundAny = false;

    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 10; ++j) {
            bool isMin = true;

            for (int di = -1; di <= 1; ++di) {
                for (int dj = -1; dj <= 1; ++dj) {
                    if (di == 0 && dj == 0) continue;

                    int ni = i + di;
                    int nj = j + dj;

                    if (ni >= 0 && ni < 10 && nj >= 0 && nj < 10) {
                        if (matrix[ni][nj] <= matrix[i][j]) {
                            isMin = false;
                        }
                    }
                }
            }

            if (isMin) {
                std::cout << "Значение: " << matrix[i][j] 
                          << " на позиции [" << i << "][" << j << "]\n";
                foundAny = true;
            }
        }
    }

    if (!foundAny) {
        std::cout << "Локальных минимумов не найдено.\n";
    }

    return 0;
}
