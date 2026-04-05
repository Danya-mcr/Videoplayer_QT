#include <QApplication>
#include "frontend.h"
#include "backend.h"

int main(int argc, char* argv[]) {
    QApplication a(argc, argv);
    PlayerBackend backend;
    PlayerFrontend frontend;
    frontend.setBackend(&backend);
    frontend.show();
    return a.exec();
}
