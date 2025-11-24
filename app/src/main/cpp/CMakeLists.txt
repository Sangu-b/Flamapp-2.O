cmake_minimum_required(VERSION 3.22.1 FATAL_ERROR)

project("flamapp-native-lib")

add_library(
    flamapp-native-lib
    SHARED
    native-lib.cpp)

find_library(log-lib log)

target_link_libraries(
    flamapp-native-lib
    ${log-lib})
