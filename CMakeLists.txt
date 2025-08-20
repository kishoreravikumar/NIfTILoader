cmake_minimum_required(VERSION 3.16)

project(NIfTILoader VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets LinguistTools)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets LinguistTools)

qt_standard_project_setup()

set(SOURCES
    src/main.cpp
    src/mainwindow.cpp
    src/volumeRenderer.cpp
    src/filemanager.cpp
)

set(HEADERS
    src/mainwindow.h
    src/volumeRenderer.h
    src/fileManager.h
)
find_package(Qt6 REQUIRED COMPONENTS Core)

add_executable(NIfTILoader ${SOURCES} ${HEADERS}
    src/filemanager.h src/filemanager.cpp
    src/volumerenderer.h src/volumerenderer.cpp)
# VTK 9.x modules needed for NIfTI + Qt widget + basic image viewing
find_package(VTK REQUIRED)
target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt6::Widgets
    Qt6::OpenGLWidgets
    ${VTK_LIBRARIES}
)

# For QVTKOpenGLNativeWidget header
target_include_directories(${PROJECT_NAME} PRIVATE ${VTK_INCLUDE_DIRS})

# Ensure Qt plugins are found at runtime when running from the build tree (Windows convenience)
if(WIN32)
include(GNUInstallDirs)
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
COMMAND ${CMAKE_COMMAND} -E copy_if_different
$<TARGET_FILE:Qt6::Widgets>
$<TARGET_FILE_DIR:${PROJECT_NAME}>)
endif()


# --- Install (optional) ---
install(TARGETS ${PROJECT_NAME} RUNTIME DESTINATION bin)
