#include <QApplication>
#include "dialog.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    Dialog dlg;
    dlg.setWindowTitle("通訊錄");
    dlg.show();

    return app.exec();
}
