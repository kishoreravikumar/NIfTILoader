#include "volumerenderer.h"
#include <QProgressBar>
#include <QString>
#include <stdexcept>
#include <vtkSmartPointer.h>
#include <vtkNIFTIImageReader.h>
#include <vtkImageViewer2.h>
#include <vtkRenderWindow.h>
#include <vtkRenderer.h>
#include <vtkCallbackCommand.h>
#include <vtkCommand.h>
#include <vtkCamera.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkInteractorStyleImage.h>
#include <QVTKOpenGLNativeWidget.h>

struct VolumeRenderer::Impl {
    vtkSmartPointer<vtkNIFTIImageReader> reader;
    vtkSmartPointer<vtkImageViewer2> viewer;
    vtkSmartPointer<vtkRenderer> renderer;
    int orientation = 0; // 0 axial(XY),1 coronal(XZ),2 sagittal(YZ)
};

VolumeRenderer::VolumeRenderer(QVTKOpenGLNativeWidget* view, QObject* parent)
    : QObject(parent), view_(view), d(std::make_unique<Impl>()) {
    d->renderer = vtkSmartPointer<vtkRenderer>::New();
    d->viewer = vtkSmartPointer<vtkImageViewer2>::New();
    d->viewer->SetRenderer(d->renderer);
    d->viewer->SetRenderWindow(view_->renderWindow());

    installInteractorStyle();
}
void VolumeRenderer::installInteractorStyle() {
    auto* iren = view_->renderWindow()->GetInteractor();
    if (!iren) {
        view_->renderWindow()->InitializeFromCurrentContext();
        view_->renderWindow()->Render();
        iren = view_->renderWindow()->GetInteractor();
    }
    if (iren) {
        auto style = vtkSmartPointer<vtkInteractorStyleImage>::New();
        iren->SetInteractorStyle(style);
    }
}

void VolumeRenderer::loadNifti(const QString& filePath, QProgressBar* progress) {
    d->reader = vtkSmartPointer<vtkNIFTIImageReader>::New();

    const QByteArray path = filePath.toUtf8();
    // Ask VTK if it can read this file before Update()
    if (!d->reader->CanReadFile(path.constData())) {
        throw std::runtime_error("Unsupported file format. Only .nii and .nii.gz are supported.");
    }

    d->reader->SetFileName(filePath.toUtf8().constData());

    // Progress callback to update QProgressBar
    vtkSmartPointer<vtkCallbackCommand> progressCallback = vtkSmartPointer<vtkCallbackCommand>::New();
    progressCallback->SetClientData(progress);
    progressCallback->SetCallback([](vtkObject* caller, unsigned long eid, void* clientData, void*){
        QProgressBar* bar = static_cast<QProgressBar*>(clientData);
        auto* r = static_cast<vtkNIFTIImageReader*>(caller);
        int pct = static_cast<int>(r->GetProgress() * 100.0);
        if (bar) bar->setValue(pct);
    });
    d->reader->AddObserver(vtkCommand::ProgressEvent, progressCallback);

    // Update (may throw in our wrapper if fails)
    try {
        d->reader->Update();
    } catch(...) {
        throw std::runtime_error("VTK failed to read the NIfTI file.");
    }

    // Connect to viewer & reset camera
    d->viewer->SetInputConnection(d->reader->GetOutputPort());
    setOrientation(d->orientation);
    d->viewer->GetRenderer()->ResetCamera();
    d->viewer->Render();

    if (progress) progress->setValue(100);
}

void VolumeRenderer::setOrientation(int idx) {
    d->orientation = idx;
    switch (idx) {
    case 0: d->viewer->SetSliceOrientationToXY(); break; // axial (Z slices)
    case 1: d->viewer->SetSliceOrientationToXZ(); break; // coronal (Y slices)
    case 2: d->viewer->SetSliceOrientationToYZ(); break; // sagittal (X slices)
    default: d->viewer->SetSliceOrientationToXY(); break;
    }
    d->viewer->Render();
}

void VolumeRenderer::setSlice(int slice) {
    d->viewer->SetSlice(slice);
    d->viewer->Render();
}

void VolumeRenderer::getSliceRange(int& minS, int& maxS) const {
    minS = d->viewer->GetSliceMin();
    maxS = d->viewer->GetSliceMax();
}

void VolumeRenderer::resetView() {
    if (auto* ren = d->viewer->GetRenderer()) {
        ren->ResetCamera();
        d->viewer->Render();
    }
}

void VolumeRenderer::rotateView(double degrees) {
    if (auto* cam = d->viewer->GetRenderer()->GetActiveCamera()) {
        cam->Roll(degrees);
        d->viewer->Render();
    }
}
