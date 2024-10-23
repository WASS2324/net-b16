cmake_minimum_required(VERSION 3.3)


project(game_project)

link_directories(${CMAKE_SOURCE_DIR})
link_directories(${LIBRARY_PATH})
enable_testing()
include(CTest)

add_executable(game_text game_text.c)

target_link_libraries(game_text game)

add_executable(game_test_ankasdi game_test_ankasdi.c)
target_link_libraries(game_test_ankasdi game)
add_executable(game_test_whaddadou game_test_whaddadou.c)
add_executable(game_test_lakacimi game_test_lakacimi.c)


add_test(NAME test_ankasdi_game_is_connected COMMAND ./game_test_ankasdi game_is_connected)
add_test(NAME test_ankasdi_dummy COMMAND ./game_test_ankasdi dummy)
add_test(NAME test_ankasdi_get_adjacent_square COMMAND ./game_test_ankasdi get_adjacent_square)
add_test(NAME test_ankasdi_game_is_well_paired COMMAND ./game_test_ankasdi game_is_well_paired)
add_test(NAME test_ankasdi_game_default COMMAND ./ game_test_ankasdi game_default)
add_test(NAME test_ankasdi_game_default_solution COMMAND ./game_test_ankasdi game_default_solution)
add_test(NAME test_ankasdi_test_game_check_edge COMMAND ./game_test_ankasdi game_check_edge)
add_test(test_whaddadou_dummy ./game_test_whaddadou dummy)
add_test(test_lakacimi_dummy ./game_test_lakacimi dummy)
