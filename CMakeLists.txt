cmake_minimum_required(VERSION 3.20)
project(DMHomework4)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(task5 task5/main.cpp)
add_executable(task6 task6/main.cpp)
add_executable(task7 task_7/main.cpp)

add_executable(task5_tests task5/tests.cpp)
add_executable(task6_tests task6/tests.cpp)
add_executable(task7_tests task_7/tests.cpp)

enable_testing()

add_test(NAME Task5Tests COMMAND task5_tests)
add_test(NAME Task6Tests COMMAND task6_tests)
add_test(NAME Task7Tests COMMAND task7_tests)
