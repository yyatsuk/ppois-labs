#pragma once

#include <algorithm>
#include <cstddef>
#include <functional>
#include <iterator>
#include <utility>

template <typename It, class Compare>
void compare_exchange(It a, It b, Compare& comp) {
    if (comp(*b, *a)) {
        std::iter_swap(a, b);
    }
}

template <typename It, class Compare>
void network_layer(It first, std::size_t n, std::size_t p, std::size_t r, std::size_t d,
                   Compare& comp) {
    using Diff = typename std::iterator_traits<It>::difference_type;
    for (std::size_t i = 0; i + d < n; ++i) {
        if ((i & p) == r) {
            compare_exchange(first + static_cast<Diff>(i), first + static_cast<Diff>(i + d), comp);
        }
    }
}

template <typename It, class Compare>
void network_pass(It first, std::size_t n, std::size_t p, std::size_t top, Compare& comp) {
    std::size_t q = top;
    std::size_t r = 0;
    std::size_t d = p;
    while (true) {
        network_layer(first, n, p, r, d, comp);
        if (q == p) {
            return;
        }
        d = q - p;
        q /= 2;
        r = p;
    }
}

template <typename It, class Compare = std::less<>>
void sorting_network_sort(It first, It last, Compare comp = Compare()) {
    const auto n = static_cast<std::size_t>(last - first);
    if (n < 2) {
        return;
    }
    std::size_t power = 1;
    while (power < n) {
        power *= 2;
    }
    const std::size_t top = power / 2;
    for (std::size_t p = top; p > 0; p /= 2) {
        network_pass(first, n, p, top, comp);
    }
}

template <typename Range, class Compare = std::less<>>
void sorting_network_sort(Range& range, Compare comp = Compare()) {
    sorting_network_sort(std::begin(range), std::end(range), comp);
}