#pragma once
#include <iostream>

#include "View.h"
#include "Student.h"

/// 展示全部学生：直接读 database
class ShowAllView : public View {
public:
    explicit ShowAllView(Table<Student>& db) : View(db) {}

    int action() override;
};