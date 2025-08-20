#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <QString>
class QWidget;

class FileManager {
public:
    static QString openNiftiDialog(QWidget* parent);
};

#endif // FILEMANAGER_H
