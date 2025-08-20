#include <QApplication>
#include "mainwindow.h"
#include <vtkOutputWindow.h>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    // disable VTK's default message window
    vtkOutputWindow::SetGlobalWarningDisplay(false);
    MainWindow w;
    w.resize(1200, 800);
    w.show();
    return app.exec();
}
