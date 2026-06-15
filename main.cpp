#include "Router.h"
#include "Student.h"
#include "Table.h"


int main() {
    system("chcp 65001");
    Table<Student> db;
    db.load("students.txt");
    Router router(db);
    router.run();
    db.save("students.txt");
    return 0;
}