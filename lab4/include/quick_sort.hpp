#pragma once

#include <algorithm>
#include <functional>
#include <iterator>

/// Разбиение Хоара по среднему элементу. Возвращает итератор j такой, что
/// все элементы [first, j] не больше опорного, а элементы (j, last) не меньше.
template <typename It, class Compare>
It hoare_partition(It first, It last, Compare& comp) {
    const auto pivot = *(first + (last - first - 1) / 2);
    It i = first;
    It j = last - 1;
    while (true) {
        while (comp(*i, pivot)) {
            ++i;
        }
        while (comp(pivot, *j)) {
            --j;
        }
        if (i >= j) {
            return j;
        }
        std::iter_swap(i, j);
        ++i;
        --j;
    }
}

/// Сортирует диапазон [first, last) быстрой сортировкой.
/// Рекурсия идёт по меньшей части, большая обрабатывается циклом (глубина O(log n)).
template <typename It, class Compare = std::less<>>
void quick_sort(It first, It last, Compare comp = Compare()) {
    while (last - first > 1) {
        const It split = hoare_partition(first, last, comp) + 1;
        if (split - first < last - split) {
            quick_sort(first, split, comp);
            first = split;
        } else {
            quick_sort(split, last, comp);
            last = split;
        }
    }
}

/// Сортирует целиком массив, std::vector или любой иной контейнер с итераторами произвольного доступа.
template <typename Range, class Compare = std::less<>>
void quick_sort(Range& range, Compare comp = Compare()) {
    quick_sort(std::begin(range), std::end(range), comp);
}