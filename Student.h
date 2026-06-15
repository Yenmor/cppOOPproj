#pragma once
#include <iomanip>
#include <iostream>
#include <istream>
#include <ostream>
#include <string>
#include <utility>

#include "Item.h"

class Student final : public Item {
public:
    std::string name;
    std::string id;
    long long classId;
    long long age;
    long long height;
    std::string major;

    Student() : classId(0), age(0), height(0) {
        columns = {"姓名", "学号", "班级", "年龄", "身高", "专业"};
    }

    Student(std::string name, std::string id, int classId, int age, int height, std::string major)
        : name(std::move(name)), id(std::move(id)), classId(classId), age(age),
          height(height), major(std::move(major)) {
        columns = {"姓名", "学号", "班级", "年龄", "身高", "专业"};
    }


    void print() override {
        std::cout << std::setw(14) << name
                  << std::setw(16) << id
                  << std::setw(7) << classId
                  << std::setw(10) << age
                  << std::setw(12) << height
                  << std::setw(18) << major
                  << std::endl;
    }

    /// 序列化：每字段一行
    void write(std::ostream& out) const {
        out << name    << '\n'
            << id      << '\n'
            << classId << '\n'
            << age     << '\n'
            << height  << '\n'
            << major   << '\n';
    }

    /// 反序列化：每字段一行（getline 兼容含空格的字符串字段）
    void read(std::istream& in) {
        std::string line;
        std::getline(in, name);
        std::getline(in, id);
        std::getline(in, line); classId = std::stoll(line);
        std::getline(in, line); age     = std::stoll(line);
        std::getline(in, line); height  = std::stoll(line);
        std::getline(in, major);
    }
};