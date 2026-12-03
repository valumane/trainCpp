cmake_minimum_required(VERSION 3.16)
project(tp6 LANGUAGES CXX)

add_library(ligne_commande ligne_commande.cpp)
target_compile_features(ligne_commande PUBLIC cxx_std_17)
target_include_directories(ligne_commande PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(exemple exemple.cpp)
target_link_libraries(exemple PRIVATE ligne_commande)

include(CTest)
if(BUILD_TESTING)
    add_executable(test_parsing test_parsing.cpp)
    target_link_libraries(test_parsing PRIVATE ligne_commande)
    add_test(NAME parsing COMMAND test_parsing)
endif()
