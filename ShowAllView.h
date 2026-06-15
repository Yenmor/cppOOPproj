#pragma once
#include <iostream>

#include "View.h"
#include "Student.h"

/// 展示全部学生：直接读 database
class ShowAllView : public View {
public:
    explicit ShowAllView(Table<Student>& db) : View(db) {}

    int action() override {
        if (database.size() == 0) {
            std::cout << "暂无学生数据。" << std::endl;
        } else {
            database[0].printColumns();
            for (std::size_t i = 0; i < database.size(); ++i) {
                database[i].print();
            }
        }
        std::cout << "\n输入 0 返回主菜单: ";
        int choice = 0;
        std::cin >> choice;
        if (!std::cin) {
            std::cin.clear();
            std::cin.ignore(1024, '\n');
        }
        return 0;
    }
};