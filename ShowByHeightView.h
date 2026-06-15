#pragma once
#include <iostream>
#include <vector>

#include "View.h"
#include "Student.h"

/// 按身高升序展示所有学生（桶排序：身高即桶下标）
class ShowByHeightView : public View {
public:
    explicit ShowByHeightView(Table<Student>& db) : View(db) {}

    int action() override {
        if (database.size() == 0) {
            std::cout << "暂无学生数据。" << std::endl;
            return 0;
        }

        // 桶排序：身高 ∈ [0, 300]，每个桶收同身高的学生
        constexpr int MAX_HEIGHT = 300;
        std::vector<std::vector<Student>> buckets(MAX_HEIGHT + 1);
        for (std::size_t i = 0; i < database.size(); ++i) {
            const Student& s = database[i];
            buckets[s.height].push_back(s);
        }

        // 升序遍历桶 → 顺序即按身高从矮到高
        database[0].printColumns();
        for (int h = 0; h <= MAX_HEIGHT; ++h) {
            for (auto& s : buckets[h]) {
                s.print();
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