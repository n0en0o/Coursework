cmake_minimum_required(VERSION 3.16)
project(MatrixArithmeticParallel LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_TESTS "Build test runner" ON)

add_library(matrix_core
    src/matrix.cpp
    src/storage.cpp
    src/polynomial.cpp
    src/scheduler.cpp
    src/logger.cpp
)

target_include_directories(matrix_core PUBLIC include)

if(MSVC)
    target_compile_options(matrix_core PRIVATE /W4)
else()
    target_compile_options(matrix_core PRIVATE -Wall -Wextra -Wpedantic -O2)
endif()

add_executable(matrix_app src/main.cpp)
target_link_libraries(matrix_app PRIVATE matrix_core)

# GUI приложение с FLTK
find_path(FLTK_INCLUDE_DIR FL/Fl.H
    PATHS /usr/local/include /usr/include /opt/homebrew/include
)

find_library(FLTK_LIBRARY fltk
    PATHS /usr/local/lib /usr/lib /opt/homebrew/lib
)

if(FLTK_INCLUDE_DIR AND FLTK_LIBRARY)
    message(STATUS "Found FLTK: ${FLTK_INCLUDE_DIR}")
    add_executable(matrix_gui src/gui_main.cpp)
    target_link_libraries(matrix_gui PRIVATE matrix_core)
    target_include_directories(matrix_gui PRIVATE ${FLTK_INCLUDE_DIR})
    target_link_libraries(matrix_gui PRIVATE ${FLTK_LIBRARY})
else()
    message(WARNING "FLTK not found - GUI application will not be built")
endif()

if(BUILD_TESTS)
    add_executable(matrix_tests tests/test_main.cpp)
    target_link_libraries(matrix_tests PRIVATE matrix_core)
endif()

