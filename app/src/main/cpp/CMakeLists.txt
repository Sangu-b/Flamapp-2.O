cmake_minimum_required(VERSION 3.4.1 FATAL_ERROR)

project("flamapp-native-lib")

# Set the path to OpenCV's JNI folder within the imported module
set(OpenCV_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../../../opencv/sdk/native/jni)

# Find OpenCV package
find_package(OpenCV REQUIRED)
message(STATUS "OpenCV libraries: ${OpenCV_LIBS}")

# Include OpenCV headers
include_directories(${OpenCV_INCLUDE_DIRS})

add_library(

    flamapp-native-lib

    SHARED

    native-lib.cpp

    ../../gl/GLRenderer.cpp)



find_library(log-lib log)

find_library(gles2-lib GLESv2)



include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../../gl)



target_link_libraries(

    flamapp-native-lib

    ${OpenCV_LIBS}

    ${log-lib}

    ${gles2-lib})
