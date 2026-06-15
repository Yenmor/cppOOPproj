#pragma once
#include <iostream>
#include "View.h"

/// 主菜单
class mainView : public View {
public:
    explicit mainView(Table<Student>& db) : View(db) {}

    int action() override;
};