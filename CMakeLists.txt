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
target_link_libraries(game_test_whaddadou game)
add_executable(game_test_lakacimi game_test_lakacimi.c)
target_link_libraries(game_test_lakacimi game)

add_test(NAME test_ankasdi_game_is_connected COMMAND ./game_test_ankasdi game_is_connected)
add_test(NAME test_ankasdi_dummy COMMAND ./game_test_ankasdi dummy)
add_test(NAME test_ankasdi_get_adjacent_square COMMAND ./game_test_ankasdi get_adjacent_square)
add_test(NAME test_ankasdi_game_is_well_paired COMMAND ./game_test_ankasdi game_is_well_paired)
add_test(NAME test_ankasdi_game_default COMMAND ./game_test_ankasdi game_default)

add_test(NAME test_ankasdi_game_default_solution COMMAND ./game_test_ankasdi game_default_solution)
add_test(NAME test_ankasdi_test_game_check_edge COMMAND ./game_test_ankasdi game_check_edge)
add_test(NAME test_ankasdi_test_game_has_half_edge COMMAND ./game_test_ankasdi game_has_half_edge)

add_test(test_whaddadou_dummy ./game_test_whaddadou dummy)

add_test(NAME test_lakacimi_dummy COMMAND ./game_test_lakacimi dummy)
add_test(NAME test_lakacimi_piece_orientation COMMAND ./game_test_lakacimi test_game_set_piece_orientation)
add_test(NAME test_game_set_piece_shape COMMAND ./game_test_lakacimi test_game_set_piece_shape)
add_test(NAME test_game_delete COMMAND ./game_test_lakacimi test_game_delete)
add_test(NAME test_game_equal COMMAND ./game_test_lakacimi test_game_equal)
add_test(NAME test_game_copy COMMAND ./game_test_lakacimi test_game_copy)
add_test(NAME test_game_new_empty COMMAND ./game_test_lakacimi test_game_new_empty)
add_test(NAME test_game_new COMMAND ./game_test_lakacimi test_game_new)
#ci-dessous bug numéro 5
add_test(test_whaddadou_game_orientation  ./game_test_whaddadou game_shuffle_orientation)
#Ci-dessous le bug numéro 1
add_test(test_whaddadou_game_print  ./game_test_whaddadou game_print)
#Ci-dessous bug numéro 3
add_test(test_whaddadou_game_won  ./game_test_whaddadou game_won)
add_test(test_whaddadou_game_reset_orientation  ./game_test_whaddadou game_reset_orientation)

add_test(test_whaddadou_game_get_piece_orientation  ./game_test_whaddadou game_get_piece_orientation)

#bug numéro 4 ci-dessous

add_test(test_whaddadou_game_get_piece_shape  ./game_test_whaddadou game_get_piece_shape)

#Ci-dessous le bug numéro 2
add_test(test_whaddadou_game_play_move  ./game_test_whaddadou game_play_move)