#include "Student.h"

void Student::print() {
    std::cout << std::setw(14) << name
              << std::setw(16) << id
              << std::setw(7) << classId
              << std::setw(10) << age
              << std::setw(12) << height
              << std::setw(18) << major
              << std::endl;
}

void Student::write(std::ostream& out) const {
    out << name    << '\n'
        << id      << '\n'
        << classId << '\n'
        << age     << '\n'
        << height  << '\n'
        << major   << '\n';
}

void Student::read(std::istream& in) {
    std::string line;
    std::getline(in, name);
    std::getline(in, id);
    std::getline(in, line); classId = std::stoll(line);
    std::getline(in, line); age     = std::stoll(line);
    std::getline(in, line); height  = std::stoll(line);
    std::getline(in, major);
}
