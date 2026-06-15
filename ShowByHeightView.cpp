#include "ShowByHeightView.h"

int ShowByHeightView::action() {
    if (database.size() == 0) {
        std::cout << "暂无学生数据。" << std::endl;
        return 0;
    }

    constexpr int MAX_HEIGHT = 300;
    std::vector<std::vector<Student>> buckets(MAX_HEIGHT + 1);
    for (std::size_t i = 0; i < database.size(); ++i) {
        const Student& s = database[i];
        buckets[s.height].push_back(s);
    }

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
