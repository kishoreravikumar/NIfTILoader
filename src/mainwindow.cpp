#include "mainwindow.h"
#include "volumeRenderer.h"
#include "fileManager.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QFileDialog>
#include <QLabel>
#include <QProgressBar>
#include <QComboBox>
#include <QSlider>
#include <QMessageBox>
#include <QVTKOpenGLNativeWidget.h>
#include <QStatusBar>
#include <QDebug>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent) {
    setupUi();
    connectSignals();
}

void MainWindow::setupUi() {
    auto* central = new QWidget(this);
    auto* vbox = new QVBoxLayout(central);

    // Top bar: Browse + path + progress
    auto* topBar = new QHBoxLayout();
    browseBtn_ = new QPushButton(tr("Browse NIfTI"), central);
    fileLabel_ = new QLabel(tr("No file selected"), central);
    fileLabel_->setMinimumWidth(400);
    progress_ = new QProgressBar(central);
    progress_->setRange(0, 100);
    progress_->setValue(0);

    topBar->addWidget(browseBtn_);
    topBar->addWidget(fileLabel_, /*stretch*/1);
    topBar->addWidget(progress_);

    // Controls: orientation + slice slider
    auto* controls = new QHBoxLayout();
    orientationBox_ = new QComboBox(central);
    orientationBox_->addItem(tr("Axial (XY)")); // Z slices
    orientationBox_->addItem(tr("Coronal (XZ)")); // Y slices
    orientationBox_->addItem(tr("Sagittal (YZ)")); // X slices

    sliceSlider_ = new QSlider(Qt::Horizontal, central);
    sliceSlider_->setRange(0, 0);
    sliceSlider_->setEnabled(false);

    rotateBtn_ = new QPushButton(tr("Rotate 5°"), central);
    resetBtn_  = new QPushButton(tr("Reset View"), central);

    controls->addWidget(new QLabel(tr("View:"), central));
    controls->addWidget(orientationBox_);
    controls->addSpacing(16);
    controls->addWidget(new QLabel(tr("Slice:"), central));
    controls->addWidget(sliceSlider_, 1);
    controls->addSpacing(16);
    controls->addWidget(rotateBtn_);
    controls->addWidget(resetBtn_);

    // VTK viewport
    vtkWidget_ = new QVTKOpenGLNativeWidget(central);
    renderer_ = new VolumeRenderer(vtkWidget_, this);

    vbox->addLayout(topBar);
    vbox->addLayout(controls);
    vbox->addWidget(vtkWidget_, 1);

    setCentralWidget(central);
    statusBar()->showMessage(tr("Ready"));
}

void MainWindow::connectSignals() {
    connect(browseBtn_, &QPushButton::clicked, this, &MainWindow::onBrowse);
    connect(orientationBox_, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onOrientationChanged);
    connect(sliceSlider_, &QSlider::valueChanged, this, &MainWindow::onSliceChanged);
    connect(rotateBtn_, &QPushButton::clicked, this, &MainWindow::onRotate);
    connect(resetBtn_,  &QPushButton::clicked, this, &MainWindow::onResetView);
}

static bool isNiftiPath(const QString& p) {
    QFileInfo fi(p);
    const auto base = fi.suffix().toLower();              // e.g. "nii" or "gz"
    if (base == "nii") return true;
    if (base == "gz") {
        // handle .nii.gz (double suffix)
        const auto name = fi.fileName().toLower();
        return name.endsWith(".nii.gz");
    }
    return false;
}

void MainWindow::onBrowse() {
    const QString file = FileManager::openNiftiDialog(this);
    if (file.isEmpty()) return;

    if (!isNiftiPath(file)) {
        QMessageBox::warning(this, tr("Unsupported file"),
                             tr("Please select a NIfTI file (.nii or .nii.gz)."));
        return;
    }

    fileLabel_->setText(file);
    progress_->setValue(0);
    statusBar()->showMessage(tr("Loading %1 ...").arg(file));

    try {
        renderer_->loadNifti(file, progress_);
        updateSliceControls();
        statusBar()->showMessage(tr("Loaded: %1").arg(file), 4000);
    } catch (const std::exception& e) {
        QMessageBox::critical(this, tr("Load Error"), e.what());
        statusBar()->showMessage(tr("Error loading file"), 4000);
    }
}

void MainWindow::onOrientationChanged(int idx) {
    renderer_->setOrientation(idx);
    updateSliceControls();
}

void MainWindow::onSliceChanged(int value) {
    renderer_->setSlice(value);
}

void MainWindow::updateSliceControls() {
    int minS=0, maxS=0, curS=0;
    renderer_->getSliceRange(minS, maxS);
    // Force curS to be the midpoint between min and max
    curS = (minS + maxS) / 2;
    qDebug() << "minS ="<< minS << ", maxS ="<< maxS << ", curS="<< curS;
    sliceSlider_->setRange(minS, maxS);
    sliceSlider_->setEnabled(maxS > minS);
    sliceSlider_->setValue(curS);
}

void MainWindow::onRotate() {
    if (renderer_) {
        renderer_->rotateView(5.0);   // rotate +5 degrees each click
    }
}

void MainWindow::onResetView() {
    if (renderer_) {
        renderer_->resetView();
    }
}

