cmake_minimum_required(VERSION 3.3)
project(game_test_anis)


link_directories(${CMAKE_SOURCE_DIR})


enable_testing()


add_executable(game_test_ankasdi game_test_ankasdi.c)

add_test(NAME test_ankasdi_dummy COMMAND ./game_test_ankasdi dummy)
