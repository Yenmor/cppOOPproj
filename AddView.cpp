#include "AddView.h"

int AddView::action() {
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
    return 0;
}
