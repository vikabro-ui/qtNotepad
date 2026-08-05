#include "notepadqt.h"
#include <QIcon>
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    Notepadqt w;
    QIcon icon(":/notepad_image/notepad-vector-icon.jpg");
    w.setWindowIcon(icon);
    w.show();
    return QApplication::exec();
}
