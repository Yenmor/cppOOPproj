#pragma once
#include <iostream>
#include <string>

#include "View.h"
#include "Student.h"

/// 编辑学生：按下标定位 → 重新录入 → 直接 database.edit()
class EditView : public View {
public:
    explicit EditView(Table<Student>& db) : View(db) {}

    int action() override;
};