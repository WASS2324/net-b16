cmake_minimum_required(VERSION 3.3)

project(game_project)

# Définir les répertoires d'inclusion
include_directories(${CMAKE_SOURCE_DIR})

# Ajouter la bibliothèque queue
add_library(queue STATIC
    queue.c
)

# Ajouter la bibliothèque game et lier queue
add_library(game STATIC
    game.c
    game_aux.c
    game_ext.c
)
target_link_libraries(game PUBLIC queue)

# Fonction pour ajouter un exécutable de test avec les bonnes liaisons
function(add_game_test name source)
    add_executable(${name} ${source})
    target_link_libraries(${name} PRIVATE game queue)
endfunction()

# Ajouter les exécutables
add_game_test(game_text game_text.c)
add_game_test(game_test_ankasdi game_test_ankasdi.c)
add_game_test(game_test_whaddadou game_test_whaddadou.c)
add_game_test(game_test_lakacimi game_test_lakacimi.c)
add_game_test(game_test_ext game_test_ext.c)

# Si USEV2 est activé, ajouter game_test
if(USEV2)
    add_executable(game_test
        game_test.c
        game_examples.c
        game_test_v0.c
        game_test_v1.c
        game_test_v2.c
    )
    target_link_libraries(game_test PRIVATE game queue)
endif()

# Activer les tests
enable_testing()

# Définir les tests
add_test(NAME test_ankasdi_game_is_connected COMMAND game_test_ankasdi game_is_connected)
add_test(NAME test_ankasdi_dummy COMMAND game_test_ankasdi dummy)
add_test(NAME test_ankasdi_get_adjacent_square COMMAND game_test_ankasdi get_adjacent_square)
add_test(NAME test_ankasdi_game_is_well_paired COMMAND game_test_ankasdi game_is_well_paired)
add_test(NAME test_ankasdi_game_default COMMAND game_test_ankasdi game_default)
add_test(NAME test_ankasdi_game_default_solution COMMAND game_test_ankasdi game_default_solution)

add_test(NAME test_lakacimi_dummy COMMAND game_test_lakacimi dummy)
add_test(NAME test_lakacimi_piece_orientation COMMAND game_test_lakacimi test_game_set_piece_orientation)
add_test(NAME test_game_set_piece_shape COMMAND game_test_lakacimi test_game_set_piece_shape)
add_test(NAME test_game_delete COMMAND game_test_lakacimi test_game_delete)

add_test(NAME test_whaddadou_dummy COMMAND game_test_whaddadou dummy)
add_test(NAME test_whaddadou_game_orientation COMMAND game_test_whaddadou game_shuffle_orientation)
add_test(NAME test_whaddadou_game_print COMMAND game_test_whaddadou game_print)
add_test(NAME test_whaddadou_game_won COMMAND game_test_whaddadou game_won)

# Tests pour les extensions
add_test(NAME test_game_new_ext COMMAND game_test_ext game_new_ext)
add_test(NAME test_game_new_empty_ext COMMAND game_test_ext game_new_empty_ext)
add_test(NAME test_game_nb_cols COMMAND game_test_ext game_nb_cols)
add_test(NAME test_game_nb_rows COMMAND game_test_ext game_nb_rows)
add_test(NAME test_game_is_wrapping COMMAND game_test_ext game_is_wrapping)
