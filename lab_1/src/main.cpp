#include <iostream>
#include <string>
#include <vector>
#include <random>
#include <cstddef>
#include <algorithm>
#include <chrono>

std::vector<int> generateUnsortedArray(std::size_t n,
                                       int minValue = 0,
                                       int maxValue = 100) {
    if (minValue > maxValue) {
        std::swap(minValue, maxValue);
    }

    // Инициализируем генератор один раз на поток
    static thread_local std::mt19937 rng{std::random_device{}()};
    std::uniform_int_distribution<int> dist(minValue, maxValue);

    std::vector<int> arr(n);
    for (int& x : arr) {
        x = dist(rng);
    }
    return arr;
}


void insert_sort(std::vector<int>& arr){
    int n = arr.size();
    for (int i = 1; i <n; i++){
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            --j;
        }
        arr[j + 1] = key;
    }
}

void quickSort(std::vector<int>& arr, int low, int high) {
    if (low >= high) {
        return;
    }

    // Опорный элемент — последний в текущем диапазоне
    int pivot = arr[high];

    // i указывает на последний элемент, который <= pivot
    int i = low - 1;

    for (int j = low; j < high; ++j) {
        if (arr[j] <= pivot) {
            ++i;
            std::swap(arr[i], arr[j]);
        }
    }

    // Ставим опорный элемент на его окончательное место
    std::swap(arr[i + 1], arr[high]);
    int pivotIndex = i + 1;

    // Рекурсивно сортируем левую и правую части
    quickSort(arr, low, pivotIndex - 1);
    quickSort(arr, pivotIndex + 1, high);
}
void quickSort(std::vector<int>& arr) {
    if (!arr.empty()) {
        quickSort(arr, 0, static_cast<int>(arr.size()) - 1);
    }
}

void printArray(const std::vector<int>& arr) {
    for (int x : arr) std::cout << x << ' ';
    std::cout << '\n';
}

void versus_battle(const std::vector<int>& a){
    
    std::cout << "Начальные данные:\n";
    for (int x : a) {
        std::cout << x << ' ';
    }
    std::cout << '\n';


    std::vector<int> test_insert = a;
    auto start = std::chrono::high_resolution_clock::now();
    insert_sort(test_insert);  
    auto end = std::chrono::high_resolution_clock::now(); 
    std::chrono::duration<double> delta = end - start;
    std::cout << "Вставка: ";
    printArray(test_insert);
    std::cout << "Время работы "<< delta.count()<< " секунд" << std::endl;


    std::vector<int> test_quick = a;
    auto start_2 = std::chrono::high_resolution_clock::now();
    quickSort(test_quick);  
    auto end_2 = std::chrono::high_resolution_clock::now(); 
    std::chrono::duration<double> delta_2 = end_2 - start_2;
    std::cout << "<Быстрый: ";
    printArray(test_insert);
    std::cout << "Время работы "<< delta_2.count()<< " секунд" << std::endl;

}


int main() {
    std::cout << "Привет!\n";
    int n, min, max;
    std::cout << "Введи размеры (n, min, max)\n";
    std::cin >>n;
    std::cin >>min;
    std::cin >> max;

    std::vector<int> a = generateUnsortedArray(n, min, max);
    versus_battle(a);

    std::cout << std::endl << "Случай уже отсортированного массива\n";
    std::vector<int> b = a;
    quickSort(b); 
    versus_battle(b);

    return 0;
}