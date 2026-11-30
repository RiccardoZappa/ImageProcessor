cmake_minimum_required(VERSION 3.21)
# Enable both CXX (C++) and CUDA languages
project(Slam LANGUAGES CXX CUDA)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find packages installed by vcpkg
find_package(Eigen3 CONFIG REQUIRED)
find_package(fmt CONFIG REQUIRED)

# Add your source files (.cpp or .cu)
add_executable(Slam src/main.cpp src/eigen_tutorial.cpp src/mat_gpu.cu)

# Link librariess
target_link_libraries(Slam PRIVATE Eigen3::Eigen fmt::fmt)