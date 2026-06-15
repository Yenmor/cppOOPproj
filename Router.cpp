#include "Router.h"

#include <iostream>

#include "mainView.h"
#include "ShowAllView.h"
#include "AddView.h"
#include "EditView.h"
#include "DeleteView.h"
#include "ShowByHeightView.h"

Router::Router(Table<Student>& t) : db(t) { registerRoutes(); }

void Router::registerRoutes() {
    routes.resize(6);
    routes[0] = std::make_unique<mainView>(db);
    routes[1] = std::make_unique<ShowAllView>(db);
    routes[2] = std::make_unique<AddView>(db);
    routes[3] = std::make_unique<EditView>(db);
    routes[4] = std::make_unique<DeleteView>(db);
    routes[5] = std::make_unique<ShowByHeightView>(db);
}

void Router::run() {
    while (current != -1) {
        current = routes[current]->action();
    }
    std::cout << "再见~" << std::endl;
}