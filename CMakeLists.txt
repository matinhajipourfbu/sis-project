cmake_minimum_required(VERSION 3.16)
project(StudentInformationSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED IMPORTED_TARGET libpqxx)

add_executable(sis src/main.cpp)
target_include_directories(sis PRIVATE include)
target_link_libraries(sis PRIVATE PkgConfig::PQXX)

enable_testing()
add_executable(validation_tests tests/validation_tests.cpp)
target_include_directories(validation_tests PRIVATE include)
add_test(NAME validation COMMAND validation_tests)
