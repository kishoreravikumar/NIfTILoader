#ifndef VOLUMERENDERER_H
#define VOLUMERENDERER_H

#include <QObject>
#include <memory>

class QProgressBar;
class QVTKOpenGLNativeWidget;

namespace vtk {
class vtkObject;
}

class VolumeRenderer : public QObject {
    Q_OBJECT
public:
    explicit VolumeRenderer(QVTKOpenGLNativeWidget* view, QObject* parent = nullptr);

    void loadNifti(const QString& filePath, QProgressBar* progress);

    // 0: axial(XY), 1: coronal(XZ), 2: sagittal(YZ)
    void setOrientation(int idx);
    void setSlice(int slice);
    void getSliceRange(int& minS, int& maxS) const;
    void resetView();              // resets camera
    void rotateView(double deg);   // rolls camera by 'deg' degrees

private:
    void installInteractorStyle();

    QVTKOpenGLNativeWidget* view_{};

    // forward-declared smart pointers to avoid heavy headers
    struct Impl;
    std::unique_ptr<Impl> d;
};

#endif // VOLUMERENDERER_H
