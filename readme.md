# Qt + VTK NIfTI Viewer

A minimal Qt Widgets desktop application that uses **VTK** to load and visualize NIfTI volumes (`.nii`, `.nii.gz`).

## Features
- Open NIfTI files via **Browse** button (`QFileDialog`).
- Supports compressed (`.nii.gz`) and uncompressed (`.nii`) files.
- Displays volume slices using `vtkImageViewer2`.
- Orientation control: **Axial**, **Coronal**, **Sagittal** views.
- Slice navigation with a slider.
- Progress bar during load.
- Error handling with `QMessageBox`.
- Interaction features:
  - **Mouse wheel** → zoom.
  - **Right mouse drag** → zoom.
  - **Middle mouse drag** → pan.
  - **Left mouse drag** → window/level (contrast/brightness).
  - **R key** → reset view.
- Additional GUI buttons:
  - Rotate view (+5° per click).
  - Reset view.

## Requirements
- **Qt 6** (built with MSVC, e.g., `msvc2022_64`)
- **VTK 9.5+** built with Qt support (`VTK_GROUP_ENABLE_Qt=ON`)
- CMake ≥ 3.16
- Compiler: MSVC 2019/2022 (x64)

## Build Instructions
```bash
# Configure
cmake -S . -B build \
  -D CMAKE_PREFIX_PATH="C:/Qt/6.9.1/msvc2022_64/lib/cmake/Qt6;C:/VTK/lib/cmake/vtk-9.5" \
  -D VTK_DIR="C:/VTK/lib/cmake/vtk-9.5"

# Build
cmake --build build --config Release

#install VTK
cmake --install build --prefix C:\VTK
```

Open the project in **Qt Creator** and select the matching MSVC Kit if you prefer an IDE workflow.

## ▶️ Run
Launch the app, click **Browse NIfTI**, and choose a `.nii` or `.nii.gz` file. Use the **orientation box** and **slice slider** to explore the volume.

## Project Structure
```
CMakeLists.txt
src/
  main.cpp
  MainWindow.h / MainWindow.cpp
  FileManager.h / FileManager.cpp
  VolumeRenderer.h / VolumeRenderer.cpp
README.md
```

---
Made with ❤️ using **Qt 6** and **VTK**.

