#pragma once
#include <iostream>
#include <vector>

#include "View.h"
#include "Student.h"

/// 按身高升序展示所有学生（桶排序：身高即桶下标）
class ShowByHeightView : public View {
public:
    explicit ShowByHeightView(Table<Student>& db) : View(db) {}

    int action() override;
};