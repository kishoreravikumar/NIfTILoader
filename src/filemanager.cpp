#include "fileManager.h"
#include <QFileDialog>

QString FileManager::openNiftiDialog(QWidget* parent) {
    const QString filter = QObject::tr("NIfTI files (*.nii *.nii.gz);;All files (*.*)");
    return QFileDialog::getOpenFileName(parent, QObject::tr("Open NIfTI"), QString(), filter);
}
