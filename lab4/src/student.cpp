#include "student.hpp"

#include <stdexcept>
#include <utility>

Student::Student(std::string name, std::string group, double gpa)
    : name_(std::move(name)), group_(std::move(group)), gpa_(gpa) {
    if (name_.empty()) {
        throw std::invalid_argument("Student name must not be empty");
    }
    if (gpa_ < kMinGpa || gpa_ > kMaxGpa) {
        throw std::invalid_argument("Student gpa must be in [0, 10]");
    }
}

std::ostream& operator<<(std::ostream& os, const Student& student) {
    return os << student.name() << " (" << student.group() << "): " << student.gpa();
}