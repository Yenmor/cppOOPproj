#pragma once
#include "Table.h"
#include "Student.h"

class View {
protected:
    Table<Student>& database;

public:
    explicit View(Table<Student>& db) : database(db) {}
    virtual ~View() = default;

    /// 子类重写：展示界面 + 读取用户输入，返回路由码
    virtual int action() = 0;
};