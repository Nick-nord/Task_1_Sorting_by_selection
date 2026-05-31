// задание 1 Сортировка выбором.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <vector>
#include <future>
#include <algorithm> // Для std::swap

// Структура для передачи параметров в асинхронную задачу
struct MinSearchParams {
    int* arr;
    int start_index;
    int end_index;
};

// Функция, выполняемая в отдельном потоке.
// Находит индекс минимального элемента в заданном диапазоне и возвращает его через promise.
void find_min_index_async(MinSearchParams params, std::promise<int> result_promise) {
    if (params.start_index > params.end_index || params.arr == nullptr) {
        // Обработка некорректных данных
        result_promise.set_value(-1);
        return;
    }

    int min_idx = params.start_index;
    for (int i = params.start_index + 1; i <= params.end_index; ++i) {
        if (params.arr[i] < params.arr[min_idx]) {
            min_idx = i;
        }
    }
    // Передаем результат в основной поток
    result_promise.set_value(min_idx);
}

// Функция сортировки выбором с асинхронным поиском минимума
void selection_sort_async(std::vector<int>& arr) {
    const int size = static_cast<int>(arr.size());

    for (int i = 0; i < size - 1; ++i) {
        // 1. Создаем promise и future для получения результата из потока
        std::promise<int> prom;
        std::future<int> fut = prom.get_future();

        // 2. Подготавливаем параметры для задачи
        MinSearchParams params{ arr.data(), i, size - 1 };

        // 3. Запускаем асинхронную задачу (в отдельном потоке)
        std::thread worker(find_min_index_async, params, std::move(prom));

        // 4. Основной поток ждет результат от рабочего потока.
        // Это блокирующая операция.
        int min_index = fut.get();

        // 5. Присоединяем поток (ждем его завершения)
        worker.join();

        // 6. Обмен элементов, если найденный индекс отличается от текущего
        if (min_index != i) {
            std::swap(arr[i], arr[min_index]);
        }
    }
}

int main() {
    std::vector<int> data = { 64, 25, 12, 22, 11 };

    std::cout << "The original array: ";
    for (int num : data) std::cout << num << " ";
    std::cout << "\n";

    selection_sort_async(data);

    std::cout << "Sorted array: ";
    for (int num : data) std::cout << num << " ";
    std::cout << "\n";

    return 0;
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
