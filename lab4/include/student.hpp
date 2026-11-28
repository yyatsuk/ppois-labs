#pragma once

#include <ostream>
#include <string>
#include <tuple>

/// Студент: имя, группа и средний балл (шкала 0..10).
/// Естественный порядок: по среднему баллу, затем по имени, затем по группе.
class Student {
public:
    static constexpr double kMinGpa = 0.0;
    static constexpr double kMaxGpa = 10.0;

    Student() = default;

    Student(std::string name, std::string group, double gpa);

    const std::string& name() const noexcept { return name_; }
    const std::string& group() const noexcept { return group_; }
    double gpa() const noexcept { return gpa_; }

    friend bool operator==(const Student& a, const Student& b) { return a.key() == b.key(); }
    friend bool operator!=(const Student& a, const Student& b) { return !(a == b); }
    friend bool operator<(const Student& a, const Student& b) { return a.key() < b.key(); }
    friend bool operator>(const Student& a, const Student& b) { return b < a; }
    friend bool operator<=(const Student& a, const Student& b) { return !(b < a); }
    friend bool operator>=(const Student& a, const Student& b) { return !(a < b); }

private:
    /// Ключ сравнения: балл, имя, группа.
    std::tuple<const double&, const std::string&, const std::string&> key() const noexcept {
        return std::tie(gpa_, name_, group_);
    }

    std::string name_ = "unknown";
    std::string group_;
    double gpa_ = kMinGpa;
};

/// Выводит студента в виде «имя (группа): балл».
std::ostream& operator<<(std::ostream& os, const Student& student);