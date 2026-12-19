cmake_minimum_required(VERSION 3.21)

project(CarePointHospitalManagement VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()
set(CMAKE_AUTOUIC OFF)

qt_add_executable(HospitalManagementSystem
    gui/main.cpp
    gui/mainwindow.cpp
    gui/mainwindow.h
    gui/recordservice.cpp
    gui/recordservice.h
    patient.cpp
    doctor.cpp
    appointment.cpp
    visit.cpp
)

target_include_directories(HospitalManagementSystem PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/gui"
)

target_link_libraries(HospitalManagementSystem PRIVATE Qt6::Widgets)

set_target_properties(HospitalManagementSystem PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

include(CTest)
if(BUILD_TESTING)
    add_executable(recordservice_tests
        tests/recordservice_tests.cpp
        gui/recordservice.cpp
        patient.cpp
        doctor.cpp
        appointment.cpp
        visit.cpp
    )
    target_include_directories(recordservice_tests PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}"
        "${CMAKE_CURRENT_SOURCE_DIR}/gui"
    )
    add_test(NAME recordservice COMMAND recordservice_tests)
    file(MAKE_DIRECTORY "${CMAKE_BINARY_DIR}/test-data")
    set_tests_properties(recordservice PROPERTIES
        WORKING_DIRECTORY "${CMAKE_BINARY_DIR}/test-data"
    )
endif()
