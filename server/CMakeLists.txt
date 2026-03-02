cmake_minimum_required(VERSION 3.16)

project(ColibriServer VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(QT_QML_GENERATE_QMLLS_INI ON)

find_package(Qt6 REQUIRED COMPONENTS Quick Network)

qt_standard_project_setup(REQUIRES 6.5)

qt_add_executable(ColibriServer
    main.cpp
)

qt_add_qml_module(ColibriServer
    URI ColibriSocket
    VERSION 1.0
    QML_FILES
        Main.qml
        qml/ClientsView.qml
        qml/DataView.qml
    SOURCES
        types/clientinfo.h
        types/datapacket.h
        core/clientconnection.h core/clientconnection.cpp
        core/servercore.h core/servercore.cpp
        models/clienttablemodel.h models/clienttablemodel.cpp
        models/datatablemodel.h models/datatablemodel.cpp
        controller/servercontroller.h controller/servercontroller.cpp
)

set_target_properties(ColibriServer PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_include_directories(ColibriServer PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/controller
    ${CMAKE_CURRENT_SOURCE_DIR}/core
    ${CMAKE_CURRENT_SOURCE_DIR}/models
    ${CMAKE_CURRENT_SOURCE_DIR}/types
)

target_link_libraries(ColibriServer
    PRIVATE Qt6::Quick Qt6::Network
)

install(TARGETS ColibriServer
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
