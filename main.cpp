#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
     a.setWindowIcon(QIcon("E:/Qt/work/MyNotepad/image/jishiben.svg"));
    MainWindow w;
    w.show();
    return a.exec();
}
