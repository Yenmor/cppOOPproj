#pragma once
#include <memory>
#include <vector>

#include "View.h"
#include "Student.h"
#include "Table.h"

class Router {
private:
    Table<Student>& db;
    std::vector<std::unique_ptr<View>> routes;   // 下标即路由码
    int current = 0;                              // 0 = 主菜单，-1 = 退出

    void registerRoutes();

public:
    explicit Router(Table<Student>& t) : db(t) { registerRoutes(); }
    void run();
};