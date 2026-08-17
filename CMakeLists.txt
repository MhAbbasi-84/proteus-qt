cmake_minimum_required(VERSION 3.16)
project(ProteusClone VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# به‌صورت خودکار Qt6 یا در صورت نبود، Qt5 را پیدا می‌کند
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

set(SOURCES
    src/main.cpp

    src/core/PageSize.h
    src/core/PageSize.cpp
    src/core/Project.h
    src/core/Project.cpp
    src/core/ProjectManager.h
    src/core/ProjectManager.cpp
    src/core/RecentProjectsManager.h
    src/core/RecentProjectsManager.cpp
    src/core/ComponentCatalog.h
    src/core/ComponentCatalog.cpp
    src/core/LogicTypes.h
    src/core/LogicTypes.cpp
    src/core/LogicGateModel.h
    src/core/LogicGateModel.cpp
    src/core/DFlipFlopModel.h
    src/core/DFlipFlopModel.cpp

    src/ui/AppController.h
    src/ui/AppController.cpp
    src/ui/AppStyle.h
    src/ui/AppStyle.cpp

    src/ui/startmenu/NewProjectDialog.h
    src/ui/startmenu/NewProjectDialog.cpp
    src/ui/startmenu/RecentProjectsListWidget.h
    src/ui/startmenu/RecentProjectsListWidget.cpp
    src/ui/startmenu/StartMenuWindow.h
    src/ui/startmenu/StartMenuWindow.cpp

    src/ui/library/ComponentSymbolPainter.h
    src/ui/library/ComponentSymbolPainter.cpp
    src/ui/library/SchematicPreviewWidget.h
    src/ui/library/SchematicPreviewWidget.cpp
    src/ui/library/OverviewPanel.h
    src/ui/library/OverviewPanel.cpp
    src/ui/library/ComponentLibraryPanel.h
    src/ui/library/ComponentLibraryPanel.cpp
    src/ui/library/ActiveComponentsPanel.h
    src/ui/library/ActiveComponentsPanel.cpp

    src/ui/editor/DesignScene.h
    src/ui/editor/DesignScene.cpp
    src/ui/editor/DesignView.h
    src/ui/editor/DesignView.cpp
    src/ui/editor/PlaceholderComponentItem.h
    src/ui/editor/PlaceholderComponentItem.cpp
    src/ui/editor/WireItem.h
    src/ui/editor/WireItem.cpp
    src/ui/editor/JunctionDotItem.h
    src/ui/editor/JunctionDotItem.cpp
    src/ui/editor/ComponentPropertiesDialog.h
    src/ui/editor/ComponentPropertiesDialog.cpp
    src/ui/editor/PropertiesPanel.h
    src/ui/editor/PropertiesPanel.cpp
    src/ui/editor/UndoManager.h
    src/ui/editor/UndoManager.cpp
    src/ui/editor/MainEditorWindow.h
    src/ui/editor/MainEditorWindow.cpp
)

add_executable(ProteusClone ${SOURCES})

target_include_directories(ProteusClone PRIVATE src)

target_link_libraries(ProteusClone PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
