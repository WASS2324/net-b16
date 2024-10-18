cmake_minimum_required(VERSION 3.3)


project(game_project)

link_directories(${CMAKE_SOURCE_DIR})

enable_testing()

add_executable(game_text game_text.c)

target_link_libraries(game_text game)

add_executable(game_test_ankasdi game_test_ankasdi.c)
add_executable(game_test_whaddadou game_test_whaddadou.c)
add_exectubale(game_test_lakacimi game_test_lakacimi.c)


add_test(NAME test_ankasdi_dummy COMMAND ./game_test_ankasdi dummy)
add_test(test_whaddadou_dummy ./game_test_whaddadou dummy)
add_test(test_lakacimi_dummy ./game_test_lakacimi dummy)
