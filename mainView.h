#pragma once
#include <iostream>
#include "View.h"

/// 主菜单
class mainView : public View {
public:
    explicit mainView(Table<Student>& db) : View(db) {}

    int action() override {
        std::cout << "\n===== 学生信息管理系统 =====\n"
                  << "1. 查看全部\n"
                  << "2. 添加学生\n"
                  << "3. 编辑学生\n"
                  << "4. 删除学生\n"
                  << "5. 按身高查看\n"
                  << "-1. 退出\n"
                  << "请选择: ";
        int choice = 0;
        std::cin >> choice;
        if (!std::cin) {
            std::cin.clear();
            std::cin.ignore(1024, '\n');
            return 0;
        }
        return choice;
    }
};