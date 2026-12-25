cmake_minimum_required(VERSION 3.10)

project(TaskFlow VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(TaskFlow
	src/main.cpp
 "include/Task.h" "src/Task.cpp" "include/TaskManager.h" "src/TaskManager.cpp" "include/FileStorage.h" "src/FileStorage.cpp")

target_include_directories(TaskFlow PRIVATE include)

target_compile_definitions(TaskFlow PRIVATE TASKFLOW_DATA_DIR="${CMAKE_SOURCE_DIR}/data")