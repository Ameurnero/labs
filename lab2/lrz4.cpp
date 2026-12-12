#include <iostream>
#include <vector>
#include <clocale>

int main() {
    std::setlocale(LC_ALL, "ru_RU.UTF-8");

    int n;
    std::cout << "Введите размер массива N: ";
    std::cin >> n;

    std::vector<int> arr(n);
    std::cout << "Введите " << n << " элементов массива:\n";
    for (int i = 0; i < n; ++i) {
        std::cin >> arr[i];
    }

    int k;
    std::cout << "Введите целевую сумму K: ";
    std::cin >> k;

    // Перебираем все пары элементов
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (arr[i] + arr[j] == k) {
                std::cout << "Найдены индексы: " << i << " и " << j << "\n";
                return 0; // Сразу завершаем программу, так как нужна любая пара
            }
        }
    }

    std::cout << "Такой пары нет.\n";
    return 0;
}
