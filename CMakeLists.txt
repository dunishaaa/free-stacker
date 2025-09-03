cmake_minimum_required(VERSION 3.10)
project(opencv_example)

find_package(OpenCV REQUIRED)
find_package(fmt REQUIRED)

add_executable(main main.cpp utils/Timer.cpp utils/Logger.cpp)

target_link_libraries(main 
opencv_highgui
opencv_core
opencv_imgcodecs
opencv_imgproc
opencv_highgui
fmt::fmt
)

