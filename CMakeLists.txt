cmake_minimum_required(VERSION 3.3)

project(game_project)

# Définir les répertoires d'inclusion
include_directories(${CMAKE_SOURCE_DIR})

# Ajouter la bibliothèque queue en premier
add_library(queue STATIC queue.c)

# Créer la bibliothèque game et la lier avec queue
add_library(game STATIC 
    game.c 
    game_aux.c 
    game_ext.c
)
target_link_libraries(game PRIVATE queue)

# Exécutables et leurs liens
add_executable(game_text game_text.c)
target_link_libraries(game_text game queue)

add_executable(game_test_ankasdi game_test_ankasdi.c)
target_link_libraries(game_test_ankasdi game queue)

add_executable(game_test_whaddadou game_test_whaddadou.c)
target_link_libraries(game_test_whaddadou game queue)

add_executable(game_test_lakacimi game_test_lakacimi.c)
target_link_libraries(game_test_lakacimi game queue)

add_executable(game_test_ext game_test_ext.c)
target_link_libraries(game_test_ext game queue)

add_executable(game_test_empty_ext game_test_ext.c)
target_link_libraries(game_test_empty_ext game queue)

add_executable(game_test_nb_cols game_test_ext.c)
target_link_libraries(game_test_nb_cols game queue)

add_executable(game_test_nb_rows game_test_ext.c)
target_link_libraries(game_test_nb_rows game queue)

add_executable(game_test_is_wrapping game_test_ext.c)
target_link_libraries(game_test_is_wrapping game queue)

# Si USEV2 est activé, ajouter game_test
if(USEV2)
    add_executable(game_test 
        game_test.c 
        game_examples.c 
        game_test_v0.c 
        game_test_v1.c 
        game_test_v2.c
    )
    target_link_libraries(game_test game queue)
endif()

# Activer les tests
enable_testing()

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



