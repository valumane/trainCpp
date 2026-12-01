cmake_minimum_required(VERSION 3.20)
project(chrono LANGUAGES CXX)

add_executable(chrono src/main.cpp)
target_compile_features(chrono PRIVATE cxx_std_17)
