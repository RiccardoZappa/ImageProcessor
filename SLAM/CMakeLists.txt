cmake_minimum_required(VERSION 3.21)
project(Slam LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Practice build: plain STL only. The old CUDA/Eigen sources are still in src/
# but are not compiled.
add_executable(Slam src/main.cpp)
