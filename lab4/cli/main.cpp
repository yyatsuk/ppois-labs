#include <algorithm>
#include <functional>
#include <iostream>
#include <iterator>
#include <limits>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

#include "directed_graph.hpp"
#include "quick_sort.hpp"
#include "sorting_network.hpp"
#include "student.hpp"

using Graph = DirectedGraph<std::string>;

static constexpr int kMaxNumbers = 1000;
static constexpr const char* kInvalidInput = "Некорректный ввод.\n";
static constexpr const char* kPrompt = "> ";
static constexpr const char* kYes = "да";
static constexpr const char* kNo = "нет";

/// Граф, с которым работают пункты меню задания 2.
static Graph graph;

static const char* yesNo(bool value) { return value ? kYes : kNo; }

// ---------------------------------------------------------------- ввод

/// Читает целое число. При ошибке формата просит повторить, при конце ввода возвращает nullopt.
static std::optional<int> readInt() {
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

/// Читает значение вершины (одно слово).
static std::optional<std::string> readVertex() {
    std::cout << "Значение вершины " << kPrompt;
    std::string word;
    if (std::cin >> word) {
        return word;
    }
    return std::nullopt;
}

/// Читает начало и конец ребра (два слова).
static std::optional<std::pair<std::string, std::string>> readEdge() {
    std::cout << "Начало и конец ребра " << kPrompt;
    std::string from;
    std::string to;
    if (std::cin >> from >> to) {
        return std::make_pair(from, to);
    }
    return std::nullopt;
}

// ---------------------------------------------------------------- вывод

/// Печатает подпись и все элементы диапазона через пробел.
template <typename Range>
static void printValues(const char* label, const Range& range) {
    std::cout << label << ":";
    for (const auto& value : range) {
        std::cout << ' ' << value;
    }
    std::cout << '\n';
}

static void printItem(const std::string& vertex) { std::cout << vertex; }

static void printItem(const Graph::edge_type& edge) { std::cout << edge.first << "->" << edge.second; }

/// Печатает элементы диапазона итераторов через пробел.
template <typename It>
static void printSequence(It first, It last) {
    std::for_each(first, last, [](const auto& item) {
        std::cout << ' ';
        printItem(item);
    });
    std::cout << '\n';
}

// ---------------------------------------------------------------- задание 1: сортировка

/// Запрашивает количество чисел и сами числа. При ошибке или конце ввода возвращает nullopt.
static std::optional<std::vector<int>> readNumbers() {
    std::cout << "Сколько чисел ввести? " << kPrompt;
    const auto count = readInt();
    if (!count) {
        return std::nullopt;
    }
    if (*count < 0 || *count > kMaxNumbers) {
        std::cout << kInvalidInput;
        return std::nullopt;
    }
    std::vector<int> data;
    for (int i = 0; i < *count; ++i) {
        const auto value = readInt();
        if (!value) {
            return std::nullopt;
        }
        data.push_back(*value);
    }
    return data;
}

/// Сортирует введённые числа обоими алгоритмами и сверяет результат со std::sort.
static void sortNumbers() {
    const auto data = readNumbers();
    if (!data) {
        return;
    }
    auto byQuick = *data;
    auto byNetwork = *data;
    auto byStd = *data;
    quick_sort(byQuick);
    sorting_network_sort(byNetwork);
    std::sort(byStd.begin(), byStd.end());
    printValues("Quicksort", byQuick);
    printValues("Сортирующая сеть", byNetwork);
    printValues("std::sort", byStd);
    std::cout << "Результаты совпадают со std::sort: " << yesNo(byQuick == byStd && byNetwork == byStd) << '\n';
}

/// Встроенные типы: массив double и vector<string>.
static void sortBuiltin() {
    double numbers[] = {3.5, -1.25, 8.0, 0.0, 2.75, -7.5};
    quick_sort(numbers);
    printValues("Массив double, Quicksort", numbers);
    double reversed[] = {3.5, -1.25, 8.0, 0.0, 2.75, -7.5};
    sorting_network_sort(reversed, std::greater<>());
    printValues("Массив double, сеть, по убыванию", reversed);
    std::vector<std::string> words = {"pear", "apple", "orange", "banana", "kiwi"};
    quick_sort(words);
    printValues("vector<string>, Quicksort", words);
}

/// Пользовательский класс Student: массив и vector.
static void sortStudents() {
    Student array[] = {{"Ivanov", "A1", 8.5}, {"Petrov", "B2", 6.0}, {"Sidorov", "A1", 9.25},
                       {"Kozlov", "B2", 6.0}, {"Smirnov", "C3", 7.75}};
    std::vector<Student> list(std::begin(array), std::end(array));
    quick_sort(array);
    printValues("Массив Student, Quicksort (по баллу)", array);
    sorting_network_sort(list, [](const Student& a, const Student& b) { return a.name() < b.name(); });
    printValues("vector<Student>, сеть (по имени)", list);
}

// ---------------------------------------------------------------- задание 2: граф

static void graphAddVertex() {
    if (const auto vertex = readVertex()) {
        graph.add_vertex(*vertex);
        std::cout << "Вершина добавлена.\n";
    }
}

static void graphAddEdge() {
    if (const auto edge = readEdge()) {
        graph.add_edge(edge->first, edge->second);
        std::cout << "Ребро добавлено.\n";
    }
}

static void graphRemoveVertex() {
    if (const auto vertex = readVertex()) {
        graph.remove_vertex(*vertex);
        std::cout << "Вершина удалена.\n";
    }
}

static void graphRemoveEdge() {
    if (const auto edge = readEdge()) {
        graph.remove_edge(edge->first, edge->second);
        std::cout << "Ребро удалено.\n";
    }
}

static void graphCheckVertex() {
    if (const auto vertex = readVertex()) {
        std::cout << "Вершина присутствует: " << yesNo(graph.contains_vertex(*vertex)) << '\n';
    }
}

static void graphCheckEdge() {
    if (const auto edge = readEdge()) {
        std::cout << "Ребро присутствует: " << yesNo(graph.contains_edge(edge->first, edge->second)) << '\n';
    }
}

static void graphShowCounts() {
    std::cout << "Вершин: " << graph.vertex_count() << ", рёбер: " << graph.edge_count() << '\n';
}

static void graphShowVertexDegree() {
    if (const auto vertex = readVertex()) {
        std::cout << "Степень: " << graph.degree(*vertex) << " (входящих " << graph.in_degree(*vertex)
                  << ", исходящих " << graph.out_degree(*vertex) << ")\n";
    }
}

static void graphShowEdgeDegree() {
    if (const auto edge = readEdge()) {
        std::cout << "Степень ребра: " << graph.edge_degree(edge->first, edge->second) << '\n';
    }
}

static void graphPrint() { std::cout << graph << '\n'; }

static void graphIterateVertices() {
    std::cout << "Прямо:";
    printSequence(graph.vertices_cbegin(), graph.vertices_cend());
    std::cout << "Обратно:";
    printSequence(graph.vertices_crbegin(), graph.vertices_crend());
}

static void graphIterateEdges() {
    std::cout << "Прямо:";
    printSequence(graph.edges_cbegin(), graph.edges_cend());
    std::cout << "Обратно:";
    printSequence(graph.edges_crbegin(), graph.edges_crend());
}

static void graphIterateIncident() {
    if (const auto vertex = readVertex()) {
        std::cout << "Прямо:";
        printSequence(graph.incident_cbegin(*vertex), graph.incident_cend(*vertex));
        std::cout << "Обратно:";
        printSequence(graph.incident_crbegin(*vertex), graph.incident_crend(*vertex));
    }
}

static void graphIterateAdjacent() {
    if (const auto vertex = readVertex()) {
        std::cout << "Прямо:";
        printSequence(graph.adjacent_cbegin(*vertex), graph.adjacent_cend(*vertex));
        std::cout << "Обратно:";
        printSequence(graph.adjacent_crbegin(*vertex), graph.adjacent_crend(*vertex));
    }
}

static void graphEraseVertexByIterator() {
    if (const auto vertex = readVertex()) {
        const auto next = graph.erase_vertex(graph.find_vertex(*vertex));
        std::cout << "Вершина удалена. Следующая вершина: ";
        std::cout << (next == graph.vertices_end() ? "нет" : *next) << '\n';
    }
}

static void graphEraseEdgeByIterator() {
    if (const auto edge = readEdge()) {
        graph.erase_edge(graph.find_edge(edge->first, edge->second));
        std::cout << "Ребро удалено.\n";
    }
}

static void graphCopyAndCompare() {
    Graph copy(graph);
    std::cout << "Копия: " << copy << '\n';
    std::cout << "Копия == оригинал: " << yesNo(copy == graph) << '\n';
    copy.add_vertex("extra");
    std::cout << "После добавления вершины в копию: копия != оригинал: " << yesNo(copy != graph)
              << ", оригинал < копия: " << yesNo(graph < copy) << ", оригинал >= копия: "
              << yesNo(graph >= copy) << '\n';
    copy = graph;
    std::cout << "После присваивания копия == оригинал: " << yesNo(copy == graph) << '\n';
}

static void graphLoadSample() {
    graph.clear();
    for (const char* name : {"a", "b", "c", "d"}) {
        graph.add_vertex(name);
    }
    graph.add_edge("a", "b");
    graph.add_edge("a", "c");
    graph.add_edge("b", "c");
    graph.add_edge("c", "a");
    graph.add_edge("c", "d");
    std::cout << "Загружен пример: " << graph << '\n';
}

static void graphClear() {
    graph.clear();
    std::cout << "Граф очищен.\n";
}

// ---------------------------------------------------------------- меню

struct MenuItem {
    const char* title;
    void (*handler)();
};

/// Вызывает пункт меню; ошибки графа выводятся сообщением и не прерывают программу.
static void runHandler(void (*handler)()) {
    try {
        handler();
    } catch (const GraphError& error) {
        std::cout << "Ошибка: " << error.what() << '\n';
    }
}

/// Подменю: печатает пункты, читает номер и вызывает обработчик. Выход по «0» или концу ввода.
static void runSubmenu(const char* header, const MenuItem* items, std::size_t count) {
    while (true) {
        std::cout << '\n' << header << '\n';
        for (std::size_t i = 0; i < count; ++i) {
            std::cout << (i + 1) << ". " << items[i].title << '\n';
        }
        std::cout << "0. Назад\n" << kPrompt;
        const auto choice = readInt();
        if (!choice || *choice == 0) {
            return;
        }
        if (*choice < 0 || static_cast<std::size_t>(*choice) > count) {
            std::cout << kInvalidInput;
            continue;
        }
        runHandler(items[*choice - 1].handler);
    }
}

static void sortingMenu() {
    static const MenuItem items[] = {
        {"Ввести числа и отсортировать (vector<int>)", sortNumbers},
        {"Встроенные типы: массив double и vector<string>", sortBuiltin},
        {"Пользовательский класс Student (массив и vector)", sortStudents},
    };
    runSubmenu("--- Задание 1. Сортировка ---", items, std::size(items));
}

static void graphMenu() {
    static const MenuItem items[] = {
        {"Добавить вершину", graphAddVertex},
        {"Добавить ребро", graphAddEdge},
        {"Удалить вершину", graphRemoveVertex},
        {"Удалить ребро", graphRemoveEdge},
        {"Проверить наличие вершины", graphCheckVertex},
        {"Проверить наличие ребра", graphCheckEdge},
        {"Количество вершин и рёбер", graphShowCounts},
        {"Степень вершины", graphShowVertexDegree},
        {"Степень ребра", graphShowEdgeDegree},
        {"Вывести граф", graphPrint},
        {"Обойти вершины (прямо и в обратном порядке)", graphIterateVertices},
        {"Обойти рёбра (прямо и в обратном порядке)", graphIterateEdges},
        {"Рёбра, инцидентные вершине", graphIterateIncident},
        {"Вершины, смежные вершине", graphIterateAdjacent},
        {"Удалить вершину по итератору", graphEraseVertexByIterator},
        {"Удалить ребро по итератору", graphEraseEdgeByIterator},
        {"Копирование, присваивание и сравнение", graphCopyAndCompare},
        {"Загрузить пример", graphLoadSample},
        {"Очистить граф", graphClear},
    };
    runSubmenu("--- Задание 2. Ориентированный граф (структура Вирта) ---", items, std::size(items));
}

/// Главное меню. Завершается пунктом «0» или концом ввода.
static void runMainMenu() {
    while (true) {
        std::cout << "\nЛабораторная работа №4.(вариант 14)\n"
                     "1. Задание 1. Сортировка (Quicksort, сортирующие сети)\n"
                     "2. Задание 2. Граф (ориентированный, структура Вирта)\n"
                     "0. Выход\n"
                  << kPrompt;
        const auto choice = readInt();
        if (!choice || *choice == 0) {
            return;
        }
        if (*choice == 1) {
            sortingMenu();
        } else if (*choice == 2) {
            graphMenu();
        } else {
            std::cout << kInvalidInput;
        }
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    runMainMenu();
    return 0;
}