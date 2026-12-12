cmake_minimum_required(VERSION 3.21)
project(VetClinic LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra)

add_library(vetcore src/Pet.cpp)
target_include_directories(vetcore PUBLIC include)