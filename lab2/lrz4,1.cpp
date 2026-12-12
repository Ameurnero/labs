#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
#include <unordered_map>
#include <clocale>

int main() {
    std::setlocale(LC_ALL, "ru_RU.UTF-8");

    // Создаём вектор на 1 000 000 элементов и заполняем случайными числами от 1 до 1000
    std::vector<int> arr(1000000);
    std::mt19937 gen(std::random_device{}());
    std::generate(arr.begin(), arr.end(), [&]() { return std::uniform_int_distribution<>(1, 1000)(gen); });

    int k;
    std::cout << "Массив из 1 000 000 чисел сгенерирован.\nВведите целевую сумму K: ";
    std::cin >> k;

    // Словарь хранит пары: {значение_числа : его_индекс}
    std::unordered_map<int, int> seen;

    for (int i = 0; i < arr.size(); ++i) {
        int need = k - arr[i]; // Какое число нужно в пару к текущему, чтобы получить K

        // Проверяем, встречалось ли нужное число раньше
        if (seen.count(need)) {
            std::cout << "Найдены индексы: " << seen[need] << " и " << i << "\n";
            std::cout << "Числа: " << arr[seen[need]] << " + " << arr[i] << " = " << k << "\n";
            return 0;
        }

        // Запоминаем текущее число и его индекс
        seen[arr[i]] = i;
    }

    std::cout << "Такой пары нет.\n";
    return 0;
}
