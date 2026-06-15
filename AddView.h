#pragma once
#include <iostream>
#include <string>

#include "View.h"
#include "Student.h"

/// 添加学生视图：直接写入 database
class AddView : public View {
public:
    explicit AddView(Table<Student>& db) : View(db) {}

    int action() override {
        std::string name, id, major;
        long long classId = 0, age = 0, height = 0;

        std::cout << "姓名: ";   std::cin >> name;
        std::cout << "学号: ";   std::cin >> id;
        std::cout << "班级: ";   std::cin >> classId;
        std::cout << "年龄: ";   std::cin >> age;
        std::cout << "身高: ";   std::cin >> height;
        std::cout << "专业: ";   std::cin >> major;

        database.add(Student(name, id, classId, age, height, major));
        std::cout << "添加成功！" << std::endl;
        return 0;   // 回主菜单
    }
};