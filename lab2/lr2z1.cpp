#include <iostream>
#include <clocale>

using namespace std;

void bubblesort(int* arr, int length){

    while(length != 0){
        int max_index = 0;
        for(int i = 1; i < length; i++){
            if(arr[i-1] > arr[i]){
                int temp = arr[i-1];
                arr[i-1] = arr[i];
                arr[i] = temp;

                max_index = i;
            }
        }
        length = max_index;
    }
}

int binarySearch(int* arr, int length, int target) {
    int left = 0;
    int right = length - 1;

    while (left <= right) {
        // Безопасное вычисление середины (защита от переполнения int)
        int mid = left + (right - left) / 2;

        if (arr[mid] == target) {
            return mid; // Элемент найден
        }
        if (arr[mid] < target) {
            left = mid + 1; // Ищем в правой половине
        } else {
            right = mid - 1; // Ищем в левой половине
        }
    }

    return -1; // Элемента нет в массиве
}

int main(){

    setlocale(LC_ALL, "ru_RU.UTF-8");
    
    int n;
    cout << "Введите длину массива:";
    if(!(cin >> n) || n <= 0){
        cerr << "Длиной должно быть положительное число!" << endl;

    return 1;
    }
    int* arr = new int[n];

    cout << "Введите" << n << "элементов массива";
    for(int i = 0; i < n;i++){
        if(!(cin >> arr[i])){
            cerr << "Введите числа!" << endl;
            delete[] arr;
            return 1;
        }
    }

    bubblesort(arr,n);

    for(int i = 0;i<n;i++){
        cout << arr[i] << " ";
    }
    cout << endl;

    // 2. Запрашиваем искомый элемент
    int target;
    cout << "Введите число для поиска: ";
    if (!(cin >> target)) {
        cerr << "Ошибка: нужно ввести число!" << endl;
        delete[] arr;
        return 1;
    }

    // 3. Выполняем бинарный поиск
    int resultIndex = binarySearch(arr, n, target);

    if (resultIndex != -1) {
        cout << "Элемент найден на позиции (индекс): " << resultIndex << endl;
    } else {
        cout << "Элемент не найден в массиве." << endl;
    }

    delete[] arr;

    return 0;
}



    