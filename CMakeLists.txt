cmake_minimum_required(VERSION 3.3)

project(game_project)

# Définir les répertoires d'inclusion
include_directories(${CMAKE_SOURCE_DIR})



# Créer la bibliothèque statique libg à partir des fichiers source game.c et game_aux.c , arnighd game_ext
add_library(game game.c game_aux.c game_ext.c queue.c game_tools.c game_private.c  game_random.c) 


# Créer les exécutables et lier la bibliothèque libg
add_executable(game_solve game_solve.c   # Add other .c files if they exist and are needed, e.g., game_moves.c, game_private.c
)
target_link_libraries(game_solve game)
add_executable(game_random game_random.c)
target_link_libraries(game_random game)
add_executable(game_text game_text.c)
target_link_libraries(game_text game )

add_executable(game_test_ankasdi game_test_ankasdi.c)
target_link_libraries(game_test_ankasdi game)

add_executable(game_test_whaddadou game_test_whaddadou.c)
target_link_libraries(game_test_whaddadou game )

add_executable(game_test_lakacimi game_test_lakacimi.c)
target_link_libraries(game_test_lakacimi game )

add_executable(game_test_ext game_test_ext.c)
target_link_libraries(game_test_ext game )

add_executable(game_test_empty_ext game_test_ext.c)
target_link_libraries(game_test_empty_ext game)

add_executable(game_test_nb_cols game_test_ext.c)
target_link_libraries(game_test_nb_cols game)

add_executable(game_test_nb_rows game_test_ext.c)
target_link_libraries(game_test_nb_rows game)


add_executable(game_test_is_wrapping game_test_ext.c)
target_link_libraries(game_test_is_wrapping game)



# Ajouter les tests
enable_testing()
include(CTest)

# Définir les tests anis
add_test(NAME test_ankasdi_game_is_connected COMMAND game_test_ankasdi game_is_connected)
add_test(NAME test_ankasdi_dummy COMMAND game_test_ankasdi dummy)
add_test(NAME test_ankasdi_get_adjacent_square COMMAND game_test_ankasdi get_adjacent_square)
add_test(NAME test_ankasdi_game_is_well_paired COMMAND game_test_ankasdi game_is_well_paired)
add_test(NAME test_ankasdi_game_default COMMAND game_test_ankasdi game_default)
add_test(NAME test_ankasdi_game_default_solution COMMAND game_test_ankasdi game_default_solution)
add_test(NAME test_ankasdi_test_game_check_edge COMMAND game_test_ankasdi game_check_edge)
add_test(NAME test_ankasdi_test_game_has_half_edge COMMAND game_test_ankasdi game_has_half_edge)

# Ajout des tests par bug laeticia
add_test(NAME test_lakacimi_dummy COMMAND game_test_lakacimi dummy)
add_test(NAME test_lakacimi_piece_orientation COMMAND game_test_lakacimi test_game_set_piece_orientation)
add_test(NAME test_game_set_piece_shape COMMAND game_test_lakacimi test_game_set_piece_shape)
add_test(NAME test_game_delete COMMAND game_test_lakacimi test_game_delete)
add_test(NAME test_game_equal COMMAND game_test_lakacimi test_game_equal)
add_test(NAME test_game_copy COMMAND game_test_lakacimi test_game_copy)
add_test(NAME test_game_new COMMAND game_test_lakacimi test_game_new)
add_test(NAME test_game_new_empty COMMAND game_test_lakacimi test_game_new_empty)

# Ajout des tests par bug wassim
add_test(NAME test_whaddadou_dummy COMMAND game_test_whaddadou dummy)
add_test(NAME test_whaddadou_game_orientation COMMAND game_test_whaddadou game_shuffle_orientation)
add_test(NAME test_whaddadou_game_print COMMAND game_test_whaddadou game_print)
add_test(NAME test_whaddadou_game_won COMMAND game_test_whaddadou game_won)
add_test(NAME test_whaddadou_game_reset_orientation COMMAND game_test_whaddadou game_reset_orientation)
add_test(NAME test_whaddadou_game_get_piece_orientation COMMAND game_test_whaddadou game_get_piece_orientation)
add_test(NAME test_whaddadou_game_get_piece_shape COMMAND game_test_whaddadou game_get_piece_shape)
add_test(NAME test_whaddadou_game_play_move COMMAND game_test_whaddadou game_play_move)

add_test(NAME test_game_new_ext COMMAND game_test_ext game_new_ext)
add_test(NAME test_game_new_empty_ext COMMAND game_test_empty_ext game_new_empty_ext)
add_test(NAME test_game_nb_cols COMMAND game_test_nb_cols game_nb_cols)
add_test(NAME test_game_nb_rows COMMAND game_test_nb_rows game_nb_rows)
add_test(NAME test_game_is_wrapping COMMAND game_test_is_wrapping game_is_wrapping)
add_test(NAME test_game_undo COMMAND game_test_ext game_undo)
add_test(NAME test_game_redo COMMAND game_test_ext game_redo)

# On va rajouter les test de game_tools ici 





add_executable(game_tools_test game_tools_test.c )
target_link_libraries(game_tools_test game)
add_test(test_game_load ./game_tools_test game_load)
add_test(test_game_save ./game_tools_test game_save)
add_test(test_game_random ./game_tools_test game_random)


