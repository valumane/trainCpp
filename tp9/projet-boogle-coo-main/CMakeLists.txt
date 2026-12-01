cmake_minimum_required(VERSION 3.20)
project(bogglesoluce VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)

set_property(GLOBAL PROPERTY USE_FOLDERS ON)

include(GNUInstallDirs)

option(BOGGLESOLUCE_ENABLE_TIME "Enable time measurement" ON)

# vraiment inutile mais pour votre apprentissage
option(BOGGLESOLUCE_RECURSIVE "Enable recursive mode" OFF) 

message(STATUS "PARAMETRAGE DE BOGGLESOLUCE")
message(STATUS "BOGGLESOLUCE_ENABLE_TIME = ${BOGGLESOLUCE_ENABLE_TIME}")
message(STATUS "BOGGLESOLUCE_RECURSIVE = ${BOGGLESOLUCE_RECURSIVE}")

set(HEADERS
    "header/dico.h"
    "header/grid.h"
)

set(SOURCES # attention pas de main.c!
    "src/dico.cpp"
    "src/grid.cpp"
)

# on gere les options de compilation
if(BOGGLESOLUCE_RECURSIVE)
    add_compile_definitions(BOGGLESOLUCE_RECURSIVE)
endif()
if(BOGGLESOLUCE_ENABLE_TIME)
    add_compile_definitions(ENABLE_TIME)
endif()

add_executable(bogglesoluce "src/main.cpp" ${SOURCES})
target_include_directories(bogglesoluce PUBLIC "include") # pour retrouver fibo

add_executable(up::bogglesoluce ALIAS bogglesoluce)


