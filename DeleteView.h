#pragma once
#include <iostream>

#include "View.h"
#include "Student.h"

/// 删除学生：按下标定位 → 直接 database.del()（软删除）
class DeleteView : public View {
public:
    explicit DeleteView(Table<Student>& db) : View(db) {}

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

        std::cout << "请输入要删除的下标 (-1 取消): ";
        int idx = -1;
        std::cin >> idx;
        if (!std::cin || idx < 0 || idx >= static_cast<int>(database.size())) {
            std::cin.clear();
            std::cin.ignore(1024, '\n');
            return 0;
        }

        database.del(idx);
        std::cout << "删除成功！" << std::endl;
        return 0;
    }
};