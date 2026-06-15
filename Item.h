#pragma once
#include <iomanip>
#include <iostream>
#include <vector>
#include <string>

class Item {
public:
    Item() = default;
    virtual ~Item() = default;
    virtual void print() = 0;

    std::vector<std::string> columns;
    void printColumns() const;
};