#include "ShowAllView.h"

int ShowAllView::action() {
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
