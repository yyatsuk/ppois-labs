#include <algorithm>
#include <functional>
#include <iostream>
#include <iterator>
#include <limits>
#include <optional>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

#include "quick_sort.hpp"
#include "sorting_network.hpp"
#include "student.hpp"

static constexpr int kMaxNumbers = 1000;
static constexpr const char* kInvalidInput = "Некорректный ввод.\n";
static constexpr const char* kPrompt = "> ";

/// Читает целое число. При ошибке формата просит повторить, при конце ввода возвращает nullopt.
static std::optional<int> read_int() {
    int value = 0;
    while (!(std::cin >> value)) {
        if (std::cin.eof()) {
            return std::nullopt;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << kInvalidInput;
    }
    return value;
}

/// Печатает подпись и все элементы диапазона через пробел.
template <typename Range>
static void print_values(const char* label, const Range& range) {
    std::cout << label << ":";
    for (const auto& value : range) {
        std::cout << ' ' << value;
    }
    std::cout << '\n';
}

/// Запрашивает количество чисел и сами числа. При ошибке или конце ввода возвращает nullopt.
static std::optional<std::vector<int>> read_numbers() {
    std::cout << "Сколько чисел ввести? " << kPrompt;
    const auto count = read_int();
    if (!count) {
        return std::nullopt;
    }
    if (*count < 0 || *count > kMaxNumbers) {
        std::cout << kInvalidInput;
        return std::nullopt;
    }
    std::vector<int> data;
    for (int i = 0; i < *count; ++i) {
        const auto value = read_int();
        if (!value) {
            return std::nullopt;
        }
        data.push_back(*value);
    }
    return data;
}

/// Пункт 1: сортирует введённые числа обоими алгоритмами и сверяет результат со std::sort.
static void sort_numbers() {
    const auto data = read_numbers();
    if (!data) {
        return;
    }
    auto by_quick = *data;
    auto by_network = *data;
    auto by_std = *data;
    quick_sort(by_quick);
    sorting_network_sort(by_network);
    std::sort(by_std.begin(), by_std.end());
    print_values("Quicksort", by_quick);
    print_values("Сортирующая сеть", by_network);
    print_values("std::sort", by_std);
    std::cout << "Результаты совпадают со std::sort: "
              << (by_quick == by_std && by_network == by_std ? "да" : "нет") << '\n';
}

/// Пункт 2: встроенные типы — массив double и vector<string>.
static void sort_builtin() {
    double numbers[] = {3.5, -1.25, 8.0, 0.0, 2.75, -7.5};
    quick_sort(numbers);
    print_values("Массив double, Quicksort", numbers);
    double reversed[] = {3.5, -1.25, 8.0, 0.0, 2.75, -7.5};
    sorting_network_sort(reversed, std::greater<>());
    print_values("Массив double, сеть, по убыванию", reversed);
    std::vector<std::string> words = {"pear", "apple", "orange", "banana", "kiwi"};
    quick_sort(words);
    print_values("vector<string>, Quicksort", words);
}

/// Пункт 3: пользовательский класс Student — массив и vector.
static void sort_students() {
    Student array[] = {{"Ivanov", "521701", 8.5}, {"Petrov", "521704", 6.0}, {"Sidorov", "521701", 9.25},
                       {"Kozlov", "521704", 6.0}, {"Smirnov", "521703", 7.75}};
    std::vector<Student> list(std::begin(array), std::end(array));
    quick_sort(array);
    print_values("Массив Student, Quicksort (по баллу)", array);
    sorting_network_sort(list, [](const Student& a, const Student& b) { return a.name() < b.name(); });
    print_values("vector<Student>, сеть (по имени)", list);
}

/// Главный цикл меню. Завершается пунктом «0» или концом ввода.
static void run_menu() {
    while (true) {
        std::cout << "\n Задание 1. Сортировка (вариант 14)\n"
                     "1. Ввести числа и отсортировать (vector<int>)\n"
                     "2. Встроенные типы: массив double и vector<string>\n"
                     "3. Пользовательский класс Student (массив и vector)\n"
                     "0. Выход\n"
                  << kPrompt;
        const auto choice = read_int();
        if (!choice || *choice == 0) {
            return;
        }
        switch (*choice) {
            case 1: sort_numbers(); break;
            case 2: sort_builtin(); break;
            case 3: sort_students(); break;
            default: std::cout << kInvalidInput;
        }
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    run_menu();
    return 0;
}