#pragma once
#include <iostream>

#include "View.h"
#include "Student.h"

/// 删除学生：按下标定位 → 直接 database.del()（软删除）
class DeleteView : public View {
public:
    explicit DeleteView(Table<Student>& db) : View(db) {}

    int action() override;
};