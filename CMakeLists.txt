cmake_minimum_required(VERSION 3.10)
project(opencv_example)

# Find OpenCV
find_package(OpenCV REQUIRED)
find_package(fmt REQUIRED)

# Define executable
add_executable(main main.cpp)

# Link OpenCV and OpenEXR manually to fix undefined references
target_link_libraries(main 
opencv_highgui
opencv_core
opencv_imgcodecs
opencv_imgproc
opencv_highgui
fmt::fmt
)

