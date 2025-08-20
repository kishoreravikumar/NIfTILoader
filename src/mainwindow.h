#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QPushButton;
class QLabel;
class QProgressBar;
class QComboBox;
class QSlider;
class QVTKOpenGLNativeWidget;
class VolumeRenderer;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void onBrowse();
    void onOrientationChanged(int idx);
    void onSliceChanged(int value);
    void onRotate();
    void onResetView();

private:
    void setupUi();
    void connectSignals();
    void updateSliceControls();

    QPushButton* browseBtn_{};
    QLabel* fileLabel_{};
    QProgressBar* progress_{};
    QComboBox* orientationBox_{};
    QSlider* sliceSlider_{};
    QVTKOpenGLNativeWidget* vtkWidget_{};
    VolumeRenderer* renderer_{};
    QPushButton* rotateBtn_{};
    QPushButton* resetBtn_{};
};
#endif // MAINWINDOW_H
