#pragma once
#include <iostream>
#include <string>

#include "View.h"
#include "Student.h"

/// 添加学生视图：直接写入 database
class AddView : public View {
public:
    explicit AddView(Table<Student>& db) : View(db) {}

    int action() override;
};