#include <catch2/catch_test_macros.hpp>
#include <algorithm>
#include <functional>
#include <iterator>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "quick_sort.hpp"
#include "sorting_network.hpp"
#include "student.hpp"

// ============ Quick sort (8 тестов) ============

TEST_CASE("Quick sort: sorts vector of ints", "[quick][sort]") {
    std::vector<int> data = {5, 2, 9, 1, 7, 3};
    quick_sort(data);
    REQUIRE(data == std::vector<int>{1, 2, 3, 5, 7, 9});
}

TEST_CASE("Quick sort: sorts C array", "[quick][sort]") {
    int data[] = {4, -1, 8, 0, 3};
    quick_sort(data);
    REQUIRE(std::is_sorted(std::begin(data), std::end(data)));
    REQUIRE(data[0] == -1);
    REQUIRE(data[4] == 8);
}

TEST_CASE("Quick sort: empty and single element", "[quick][sort]") {
    std::vector<int> empty;
    quick_sort(empty);
    REQUIRE(empty.empty());

    std::vector<int> single = {42};
    quick_sort(single);
    REQUIRE(single == std::vector<int>{42});
}

TEST_CASE("Quick sort: sorted, reversed and equal elements", "[quick][sort]") {
    std::vector<int> sorted = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    std::vector<int> reversed = {10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
    std::vector<int> equal(10, 7);

    quick_sort(sorted);
    quick_sort(reversed);
    quick_sort(equal);

    REQUIRE(std::is_sorted(sorted.begin(), sorted.end()));
    REQUIRE(reversed == sorted);
    REQUIRE(equal == std::vector<int>(10, 7));
}

TEST_CASE("Quick sort: custom comparator sorts descending", "[quick][sort]") {
    std::vector<int> data = {3, 1, 4, 1, 5, 9, 2, 6};
    quick_sort(data, std::greater<>());
    REQUIRE(std::is_sorted(data.begin(), data.end(), std::greater<>()));
}

TEST_CASE("Quick sort: sorts only the given range", "[quick][sort]") {
    std::vector<int> data = {9, 8, 7, 6, 5, 4, 3, 2, 1};
    quick_sort(data.begin() + 2, data.begin() + 7);
    REQUIRE(data == std::vector<int>{9, 8, 3, 4, 5, 6, 7, 2, 1});

    auto first = data.begin();
    auto last = data.end();
    quick_sort(first, last);
    REQUIRE(std::is_sorted(data.begin(), data.end()));
}

TEST_CASE("Quick sort: sorts doubles and strings", "[quick][sort]") {
    double numbers[] = {3.5, -1.25, 8.0, 0.0};
    quick_sort(numbers);
    REQUIRE(std::is_sorted(std::begin(numbers), std::end(numbers)));

    std::vector<std::string> words = {"pear", "apple", "kiwi"};
    quick_sort(words);
    REQUIRE(words == std::vector<std::string>{"apple", "kiwi", "pear"});
}

TEST_CASE("Quick sort: sorts Student objects", "[quick][sort][student]") {
    std::vector<Student> students = {{"Petrov", "B2", 6.0}, {"Ivanov", "A1", 9.0}, {"Sidorov", "A1", 7.5}};
    quick_sort(students);
    REQUIRE(students.front().name() == "Petrov");
    REQUIRE(students.back().name() == "Ivanov");

    Student array[] = {{"B", "1", 5.0}, {"A", "1", 9.0}, {"C", "1", 7.0}};
    quick_sort(array, [](const Student& a, const Student& b) { return a.name() > b.name(); });
    REQUIRE(array[0].name() == "C");
}

// ============ Sorting network (8 тестов) ============

TEST_CASE("Sorting network: sorts vector of ints", "[network][sort]") {
    std::vector<int> data = {5, 2, 9, 1, 7, 3};
    sorting_network_sort(data);
    REQUIRE(data == std::vector<int>{1, 2, 3, 5, 7, 9});
}

TEST_CASE("Sorting network: sorts C array", "[network][sort]") {
    int data[] = {4, -1, 8, 0, 3};
    sorting_network_sort(data);
    REQUIRE(std::is_sorted(std::begin(data), std::end(data)));
    REQUIRE(data[0] == -1);
    REQUIRE(data[4] == 8);
}

TEST_CASE("Sorting network: empty and single element", "[network][sort]") {
    std::vector<int> empty;
    sorting_network_sort(empty);
    REQUIRE(empty.empty());

    std::vector<int> single = {42};
    sorting_network_sort(single);
    REQUIRE(single == std::vector<int>{42});
}

TEST_CASE("Sorting network: works for every size from 0 to 20", "[network][sort]") {
    for (int size = 0; size <= 20; ++size) {
        std::vector<int> data;
        for (int value = size; value > 0; --value) {
            data.push_back(value);
        }
        sorting_network_sort(data);
        REQUIRE(std::is_sorted(data.begin(), data.end()));
    }
}

TEST_CASE("Sorting network: sorts every 0-1 input up to size 10", "[network][sort]") {
    for (std::size_t size = 0; size <= 10; ++size) {
        for (unsigned mask = 0; mask < (1u << size); ++mask) {
            std::vector<int> data(size);
            for (std::size_t i = 0; i < size; ++i) {
                data[i] = static_cast<int>((mask >> i) & 1u);
            }
            sorting_network_sort(data);
            REQUIRE(std::is_sorted(data.begin(), data.end()));
        }
    }
}

TEST_CASE("Sorting network: custom comparator sorts descending", "[network][sort]") {
    std::vector<int> data = {3, 1, 4, 1, 5, 9, 2, 6, 5};
    sorting_network_sort(data, std::greater<>());
    REQUIRE(std::is_sorted(data.begin(), data.end(), std::greater<>()));
}

TEST_CASE("Sorting network: sorts only the given range", "[network][sort]") {
    std::vector<int> data = {9, 8, 7, 6, 5, 4, 3, 2, 1};
    sorting_network_sort(data.begin() + 2, data.begin() + 7);
    REQUIRE(data == std::vector<int>{9, 8, 3, 4, 5, 6, 7, 2, 1});

    auto first = data.begin();
    auto last = data.end();
    sorting_network_sort(first, last);
    REQUIRE(std::is_sorted(data.begin(), data.end()));
}

TEST_CASE("Sorting network: result equals quick sort and std::sort", "[network][sort][student]") {
    std::vector<Student> a = {{"Ivanov", "A1", 8.5}, {"Petrov", "B2", 6.0}, {"Sidorov", "A1", 9.25},
                              {"Kozlov", "B2", 6.0}, {"Smirnov", "C3", 7.75}};
    auto b = a;
    auto c = a;
    sorting_network_sort(a);
    quick_sort(b);
    std::sort(c.begin(), c.end());
    REQUIRE(a == c);
    REQUIRE(b == c);
}

// ============ Student (5 тестов) ============

TEST_CASE("Student: getters and default values", "[student]") {
    Student student("Ivanov", "A1", 8.5);
    REQUIRE(student.name() == "Ivanov");
    REQUIRE(student.group() == "A1");
    REQUIRE(student.gpa() == 8.5);

    Student fallback;
    REQUIRE(fallback.name() == "unknown");
    REQUIRE(fallback.gpa() == Student::kMinGpa);
}

TEST_CASE("Student: invalid arguments throw", "[student]") {
    REQUIRE_THROWS_AS(Student("", "A1", 5.0), std::invalid_argument);
    REQUIRE_THROWS_AS(Student("Ivanov", "A1", -0.5), std::invalid_argument);
    REQUIRE_THROWS_AS(Student("Ivanov", "A1", 10.5), std::invalid_argument);
    REQUIRE(Student("Ivanov", "A1", Student::kMaxGpa).gpa() == Student::kMaxGpa);
}

TEST_CASE("Student: ordering by gpa, then name, then group", "[student]") {
    Student low("Zed", "A", 5.0);
    Student high("Abe", "A", 9.0);
    REQUIRE(low < high);
    REQUIRE(high > low);

    Student first("Abe", "A", 5.0);
    REQUIRE(first < low);

    Student group_a("Abe", "A", 5.0);
    Student group_b("Abe", "B", 5.0);
    REQUIRE(group_a < group_b);
    REQUIRE(group_a <= group_a);
    REQUIRE(group_b >= group_a);
}

TEST_CASE("Student: equality", "[student]") {
    Student a("Abe", "A", 5.0);
    REQUIRE(a == Student("Abe", "A", 5.0));
    REQUIRE(a != Student("Abe", "B", 5.0));
    REQUIRE(a != Student("Abe", "A", 6.0));
}

TEST_CASE("Student: output operator", "[student]") {
    std::ostringstream stream;
    stream << Student("Ivanov", "A1", 8.5);
    REQUIRE(stream.str() == "Ivanov (A1): 8.5");
}