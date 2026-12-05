#include <iostream>
#include <chrono>
#include <random>
#include <cmath>
#include <cstdlib>
#include <utility>
#include <limits>
using namespace std;


void PrintArr(const int arr[], int n) {

    for (int q = 0; q < n; q++) {
        cout << arr[q] << " ";
    }
    cout << endl;
}

void BubleSort(int arr[], int n) {

    auto t1 = std::chrono::steady_clock::now();

    for (int q = 0; q < n - 1; q++ ) {
        bool swapped = true;
        for (int w = 0; w < n - 1 - q; w++ ) {
            if (arr[w] > arr[w + 1]) {
                swap(arr[w], arr[w+1]);
                swapped = false;
            }
        }
        if (swapped) {break;}
    }
    auto t2 = std::chrono::steady_clock::now();
    auto time = chrono::duration<double, micro>(t2 - t1).count();

    cout << "Время сортировки: " << time << " микросекунд" << endl << endl;
}

void InsertionSort(int arr[], int n) {

    auto t1 = std::chrono::steady_clock::now();

    for (int q = 1; q < n; q++) {
        int key = arr[q];
        int j = q - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }

    auto t2 = std::chrono::steady_clock::now();
    auto time = chrono::duration<double, micro>(t2 - t1).count();

    cout << "Время сортировки: " << time << " микросекунд" << endl << endl;
}

void SelectionSort(int arr[], int n) {

    auto t1 = std::chrono::steady_clock::now();

    int num_min;

    for (int q = 0; q < n - 1; q++) {
        num_min = q;
        for (int w = q; w < n; w++) {
            if (arr[num_min] > arr[w]) {
                num_min = w;
            }
        }
        swap(arr[num_min], arr[q]);
    }

    auto t2 = std::chrono::steady_clock::now();
    auto time = chrono::duration<double, micro>(t2 - t1).count();

    cout << "Время сортировки: " << time << " микросекунд" << endl << endl;
}

void ShakerSort(int arr[], int n) {

    auto t1 = std::chrono::steady_clock::now();

    int start = 0;
    int end = n;
    while (start < end) {
        for (int q = start; q < end - 1; q++) {
            if (arr[q] > arr[q+1]) {
                swap(arr[q], arr[q+1]);
            }
        }
        end--;
        for (int w = end - 1; w > start; w--) {
            if (arr[w] < arr[w-1]) {
                swap(arr[w], arr[w-1]);
            }
        }
        start++;
    }

    auto t2 = chrono::steady_clock::now();
    auto time = chrono::duration<double, micro>(t2 - t1).count();

    cout << "Время сортировки: " << time << " микросекунд" << endl << endl;
}

int Swaping(int arr[], int low, int hi) {
    int i = low - 1;
    for (int q = low; q < hi; q++) {
        if (arr[hi] > arr[q]) {
            i++;
            swap(arr[i], arr[q]);
        }
    }
    swap(arr[hi], arr[i + 1]);
    return (i + 1);
}

void Sorting(int arr[], int n, int low, int hi) {
    if (low < hi) {
        int pi = Swaping(arr, low, hi);

        Sorting(arr, n, low, pi - 1);
        Sorting(arr, n, pi + 1, hi);
    }
}

void QuickSort(int arr[], int n, int low, int hi) {

    auto t1 = std::chrono::steady_clock::now();

    Sorting(arr, n, low, hi);

    auto t2 = chrono::steady_clock::now();
    auto time = chrono::duration<double, micro>(t2 - t1).count();

    cout << "Время сортировки: " << time << " микросекунд" << endl << endl;
}

void LinMinMax(const volatile int arr[], int n) {
    const int repeats = 1000;
    int min = 0, max = 0;
    auto t1 = chrono::steady_clock::now();
    for (int w = 0; w < repeats; w++) {
        min = arr[0];
        max = min;
        for (int q = 1; q < n; q++) {
            int num = arr[q];
            if (num < min) {min = num;}
            if (num > max) {max = num;}
        }
        // Сохраняем результат каждого прохода для корректного замера.
        volatile int result_min = min, result_max = max;
        (void)result_min;
        (void)result_max;
    }
    auto t2 = chrono::steady_clock::now();
    cout << min << " / " << max << endl;
    cout << "Время поиска: " << chrono::duration<double, nano>(t2 - t1).count() / repeats << " нс" << endl;
}

void SortMinMax(const volatile int arr[], int n) {
    const int repeats = 1000;
    int min = 0, max = 0;
    auto t1 = chrono::steady_clock::now();
    for (int w = 0; w < repeats; w++) {
        min = arr[0];
        max = arr[n-1];
        volatile int result_min = min, result_max = max;
        (void)result_min;
        (void)result_max;
    }
    auto t2 = chrono::steady_clock::now();
    cout << min << " / " << max << endl;
    cout << "Время поиска: " << chrono::duration<double, nano>(t2 - t1).count() / repeats << " нс" << endl;
}

void FindIndex(const int arr[], int n, int num, bool sorted, int indices[]) {
    int count = 0;
    auto t1 = chrono::steady_clock::now();
    for (int q = 0; q < n; q++) {
        if (arr[q] == num) {
            indices[count] = q;
            count++;
        }
        if (sorted && arr[q] > num) {break;}
    }
    auto t2 = chrono::steady_clock::now();
    cout << "Индексы:";
    for (int q = 0; q < count; q++) {
        cout << " " << indices[q];
    }
    if (count == 0) {cout << " нет";}
    cout << endl << "Количество элементов: " << count << endl;
    cout << "Время поиска: " << chrono::duration<double, nano>(t2 - t1).count() << " нс" << endl;
}

int BinSearch(const int arr[], int n, int search) {
    int lo = 0;
    int hi = n - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (arr[mid] == search) {return mid;}
        if (arr[mid] < search) {
            lo = mid + 1;
        } else {hi = mid - 1;}
    }
    return -1;
}

int Search(const int arr[], int n, int search) {
    for (int q = 0; q < n; q++) {
        if (arr[q] == search) {return q;}
    }
    return -1;
}

void To_to(const int arr[], int n, int b, int a) {
    int less = 0;
    int more = 0;
    auto t1 = chrono::steady_clock::now();
    for (int q = 0; q < n; q++) {
        if (arr[q] < a) {less++;}
        if (arr[q] > b) {more++;}
    }
    auto t2 = chrono::steady_clock::now();
    cout << "Линейный подсчёт. Меньше A: " << less << ", больше B: " << more << endl;
    cout << "Время подсчёта: " << chrono::duration<double, nano>(t2 - t1).count() << " нс" << endl;
}

int FindBound(const int arr[], int n, int num, bool skip_equal) {
    int lo = 0;
    int hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (arr[mid] < num || (skip_equal && arr[mid] == num)) {
            lo = mid + 1;
        } else {hi = mid;}
    }
    return lo;
}

void BinTo_to(const int arr[], int n, int b, int a) {
    auto t1 = chrono::steady_clock::now();
    int less = FindBound(arr, n, a, false);
    int more = n - FindBound(arr, n, b, true);
    auto t2 = chrono::steady_clock::now();
    cout << "Бинарный подсчёт. Меньше A: " << less << ", больше B: " << more << endl;
    cout << "Время подсчёта: " << chrono::duration<double, nano>(t2 - t1).count() << " нс" << endl;
}

int ReadInt() {
    int num;
    while (!(cin >> num)) {
        if (cin.eof() || cin.bad()) {exit(0);}
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Введите целое число: ";
    }
    return num;
}

int main() {
    cout << "Начало программы" << endl << endl << "Введите номер необходимого пункта" << endl;

    const int n = 100;
    int arr[n] = {0};
    int duplicate[n];
    mt19937 gen(random_device{}());
    uniform_int_distribution<> d(-99, 99);

    while (true) {
        cout << endl << "1. Автоматическое создание массива\n2. Ручное создание массива\n3. Вывод текущего массива для проверки\n4. Произвести Bubble Sort для текущего массива\n";
        cout << "5. Произвести Insertion Sort для текущего массива\n6. Произвести Selection Sort для текущего массива\n7. Произвести Shaker Sort для текущего массива\n";
        cout << "8. Произвести Quick Sort для текущего массива\n9. Минимум, максимум и поиск их среднего\n10. Подсчёт элементов меньше A и больше B\n";
        cout << "11. Бинарный поиск элемента\n12. Обмен элементов по индексам\n13. Замена всех элементов, кратных 3, нулями (инд.задание)\n" << endl;
        cout << "0. Завершить программу" << endl;
        int input_number = ReadInt();

        switch (input_number) {

            case 1:
                for (int q = 0; q < n; q++) {
                    arr[q] = d(gen);
                }
                cout << "Вы создали массив со случайными числами от -99 до 99\nДемонстрация: ";
                PrintArr(arr, n);
                break;

            case 2:
                cout << "Для ручного создания массива пожалуйста введите 100 целых чисел, разделяя их пробелами: ";
                for (int q = 0; q < n; q++) {
                    arr[q] = ReadInt();
                }
                cout << "Вы создали массив руками\nДемонстрация: ";
                PrintArr(arr, n);
                break;

            case 3:
                cout << "Демонстрация: ";
                PrintArr(arr, n);
                break;

            case 4:
                for (int q = 0; q < n; q++) {
                    duplicate[q] = arr[q];
                }

                cout << "Bubble Sort" << endl << "Массив до сортировки: ";
                PrintArr(arr, n);
                cout << endl;
                BubleSort(duplicate, n);
                cout << "Массив после сортировки: ";
                PrintArr(duplicate, n);
                cout << endl;
                break;

            case 5:
                for (int q = 0; q < n; q++) {
                    duplicate[q] = arr[q];
                }

                cout << "Insertion Sort" << endl << "Массив до сортировки: ";
                PrintArr(arr, n);
                cout << endl;
                InsertionSort(duplicate, n);
                cout << "Массив после сортировки: ";
                PrintArr(duplicate, n);
                cout << endl;
                break;

            case 6:
                for (int q = 0; q < n; q++) {
                    duplicate[q] = arr[q];
                }

                cout << "Selection Sort" << endl << "Массив до сортировки: ";
                PrintArr(arr, n);
                cout << endl;
                SelectionSort(duplicate, n);
                cout << "Массив после сортировки: ";
                PrintArr(duplicate, n);
                cout << endl;
                break;

            case 7:
                for (int q = 0; q < n; q++) {
                    duplicate[q] = arr[q];
                }

                cout << "Shaker Sort" << endl << "Массив до сортировки: ";
                PrintArr(arr, n);
                cout << endl;
                ShakerSort(duplicate, n);
                cout << "Массив после сортировки: ";
                PrintArr(duplicate, n);
                cout << endl;
                break;

            case 8:
                for (int q = 0; q < n; q++) {
                    duplicate[q] = arr[q];
                }

                cout << "Quick Sort" << endl << "Массив до сортировки: ";
                PrintArr(arr, n);
                cout << endl;
                QuickSort(duplicate, n, 0, n - 1);
                cout << "Массив после сортировки: ";
                PrintArr(duplicate, n);
                cout << endl;
                break;

            case 9: {
                for (int q = 0; q < n; q++) {
                    duplicate[q] = arr[q];
                }
                Sorting(duplicate, n, 0, n - 1);
                cout << "Min/max исходного массива: ";
                LinMinMax(arr, n);
                cout << "Min/max отсортированного массива: ";
                SortMinMax(duplicate, n);
                int sr = static_cast<int>(round((double(duplicate[0]) + duplicate[n-1]) / 2));
                int indices[n];
                cout << "Среднее от минимума и максимума: " << sr << endl;
                cout << "Исходный массив" << endl;
                FindIndex(arr, n, sr, false, indices);
                cout << "Отсортированный массив" << endl;
                FindIndex(duplicate, n, sr, true, indices);
                break;
            }

            case 10: {
                for (int q = 0; q < n; q++) {
                    duplicate[q] = arr[q];
                }
                Sorting(duplicate, n, 0, n - 1);
                cout << "Введите A: ";
                int a = ReadInt();
                cout << "Введите B: ";
                int b = ReadInt();
                To_to(duplicate, n, b, a);
                BinTo_to(duplicate, n, b, a);
                break;
            }

            case 11: {
                for (int q = 0; q < n; q++) {
                    duplicate[q] = arr[q];
                }
                Sorting(duplicate, n, 0, n - 1);
                cout << "Введите искомый элемент: ";
                // Чтение volatile в каждом прогоне сохраняет повторные поиски при оптимизации.
                volatile int search = ReadInt();
                const int repeats = 1000;
                int index = -1;
                volatile int result = -1;
                auto t1 = chrono::steady_clock::now();
                for (int q = 0; q < repeats; q++) {
                    result = BinSearch(duplicate, n, search);
                }
                auto t2 = chrono::steady_clock::now();
                index = result;
                if (index == -1) {cout << "Элемент не найден" << endl;}
                else {cout << "Индекс в отсортированном массиве: " << index << endl;}
                cout << "Бинарный поиск: " << chrono::duration<double, nano>(t2 - t1).count() / repeats << " нс" << endl;

                t1 = chrono::steady_clock::now();
                for (int q = 0; q < repeats; q++) {
                    result = Search(duplicate, n, search);
                }
                t2 = chrono::steady_clock::now();
                if (result != -1) {cout << "Первый индекс в отсортированном массиве: " << result << endl;}
                cout << "Линейный поиск: " << chrono::duration<double, nano>(t2 - t1).count() / repeats << " нс" << endl;
                break;
            }

            case 12: {
                cout << "Введите два индекса от 0 до " << n - 1 << ": ";
                int a = ReadInt();
                int b = ReadInt();
                if (a < 0 || a >= n || b < 0 || b >= n) {
                    cout << "Индекс за границами массива" << endl;
                    break;
                }
                // Нечётное число обменов даёт тот же результат, что и один обмен.
                const int repeats = 100001;
                volatile int &first = arr[a];
                volatile int &second = arr[b];
                auto t1 = chrono::steady_clock::now();
                for (int q = 0; q < repeats; q++) {
                    int temp = first;
                    first = second;
                    second = temp;
                }
                auto t2 = chrono::steady_clock::now();
                cout << "Среднее время обмена: " << chrono::duration<double, nano>(t2 - t1).count() / repeats << " нс" << endl;
                PrintArr(arr, n);
                break;
            }

            case 13: {
                int count = 0;
                for (int q = 0; q < n; q++) {
                    if (arr[q] % 3 == 0 && arr[q] != 0) {
                        arr[q] = 0;
                        count++;
                    }
                }
                cout << "Новый массив: ";
                PrintArr(arr, n);
                cout << "Количество замен: " << count << endl;
                break;
            }

            case 0: return 0;
            default: cout << "Такого пункта нет" << endl;
        }
    }
}
