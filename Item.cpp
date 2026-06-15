#include "Item.h"

void Item::printColumns() const {
    for (const auto& column : columns) {
        std::cout << std::setw(14) << column;
    }
    std::cout << std::endl;
}
