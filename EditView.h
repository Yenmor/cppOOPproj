#pragma once
#include <iostream>
#include <string>

#include "View.h"
#include "Student.h"

/// 编辑学生：按下标定位 → 重新录入 → 直接 database.edit()
class EditView : public View {
public:
    explicit EditView(Table<Student>& db) : View(db) {}

    int action() override {
        if (database.size() == 0) {
            std::cout << "暂无学生数据。" << std::endl;
            return 0;
        }
        database[0].printColumns();
        for (std::size_t i = 0; i < database.size(); ++i) {
            std::cout << "[" << i << "] ";
            database[i].print();
        }

        std::cout << "请输入要编辑的下标 (-1 取消): ";
        int idx = -1;
        std::cin >> idx;
        if (!std::cin || idx < 0 || idx >= static_cast<int>(database.size())) {
            std::cin.clear();
            std::cin.ignore(1024, '\n');
            return 0;
        }

        std::string name, id, major;
        int classId = 0, age = 0, height = 0;
        std::cout << "姓名: ";   std::cin >> name;
        std::cout << "学号: ";   std::cin >> id;
        std::cout << "班级: ";   std::cin >> classId;
        std::cout << "年龄: ";   std::cin >> age;
        std::cout << "身高: ";   std::cin >> height;
        std::cout << "专业: ";   std::cin >> major;

        database.edit(idx, Student(name, id, classId, age, height, major));
        std::cout << "编辑成功！" << std::endl;
        return 0;
    }
};