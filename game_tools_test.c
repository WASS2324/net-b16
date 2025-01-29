#include "game.h"

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game_aux.h"
#include "game_ext.h"
#include "game_moves.h"
#include "game_struct.h"
#include "queue.h"
#include "game_tools.h"


bool test_game_load() {
    // 1. Créer un fichier de test valide
    const char* test_filename = "test_game.txt";
    FILE* f = fopen(test_filename, "w");
    if (!f) return false;
    
    // Contenu du fichier test
    fprintf(f, "2 3 1\n");  // 2 lignes, 3 colonnes, wrapping activé
    fprintf(f, "CN SE TW\n"); // Ligne 1
    fprintf(f, "NW EC TE\n"); // Ligne 2
    fclose(f);

    // 2. Charger le jeu
    game g = game_load(test_filename);
    
    // 3. Vérifications basiques
    bool test_ok = true;
    
    if (!g) {
        fprintf(stderr, "Erreur: Chargement a échoué\n");
        test_ok = false;
    }
    
    // Vérifier les dimensions
    if (game_nb_rows(g) != 2 || game_nb_cols(g) != 3) {
        fprintf(stderr, "Erreur: Dimensions incorrectes\n");
        test_ok = false;
    }
    
    // Vérifier le wrapping
    if (!game_is_wrapping(g)) {
        fprintf(stderr, "Erreur: Wrapping devrait être activé\n");
        test_ok = false;
    }

    // 4. Vérifier le contenu des cellules (exemple pour la première cellule)
    shape s = game_get_shape(g, 0, 0);
    direction d = game_get_direction(g, 0, 0);
    
    if (s != CORNER || d != NORTH) {
        fprintf(stderr, "Erreur: Contenu cellule (0,0) incorrect\n");
        test_ok = false;
    }

    // 5. Nettoyage
    game_delete(g);
    remove(test_filename); // Supprimer le fichier temporaire
    
    return test_ok;
}

bool test_game_save() {
    // 1. Créer un jeu de test
    game g = game_new_empty_ext(2, 3, true); // 2x3 avec wrapping
    
    // Remplir avec des données connues
    for (uint i = 0; i < 2; i++) {
        for (uint j = 0; j < 3; j++) {
            game_set_shape(g, i, j, CORNER);
            game_set_direction(g, i, j, (direction)((i + j) % 4)); // Rotation des directions
        }
    }

    // 2. Sauvegarder le jeu
    const char* test_filename = "test_save.txt";
    game_save(g, test_filename);

    // 3. Recharger le jeu sauvegardé
    game g_saved = game_load(test_filename);
    
    // 4. Vérifications
    bool test_ok = true;
    
    // Comparer les métadonnées
    if (game_nb_rows(g) != game_nb_rows(g_saved) ||
        game_nb_cols(g) != game_nb_cols(g_saved) ||
        game_is_wrapping(g) != game_is_wrapping(g_saved)) {
        fprintf(stderr, "Erreur: Métadonnées différentes\n");
        test_ok = false;
    }

    // Comparer cellule par cellule
    for (uint i = 0; i < game_nb_rows(g); i++) {
        for (uint j = 0; j < game_nb_cols(g); j++) {
            if (game_get_shape(g, i, j) != game_get_shape(g_saved, i, j) ||
                game_get_direction(g, i, j) != game_get_direction(g_saved, i, j)) {
                fprintf(stderr, "Erreur: Cellule (%d,%d) différente\n", i, j);
                test_ok = false;
            }
        }
    }

    // 5. Nettoyage
    game_delete(g);
    game_delete(g_saved);
    remove(test_filename);
    
    return test_ok;
}
bool test_invalid_chars() {
    const char* filename = "invalid.txt";
    FILE* f = fopen(filename, "w");
    fprintf(f, "2 2 0\n");
    fprintf(f, "ZX QW\n"); // 'Z' et 'X' invalides
    fclose(f);
    
    game g = game_load(filename);
    bool ok = (g == NULL);
    
    if (g) game_delete(g);
    remove(filename);
    return ok;
}

bool test_invalid_chars() {
    const char* filename = "invalid.txt";
    FILE* f = fopen(filename, "w");
    fprintf(f, "2 2 0\n");
    fprintf(f, "ZX QW\n"); // 'Z' et 'X' invalides
    fclose(f);
    
    game g = game_load(filename);
    bool ok = (g == NULL);
    
    if (g) game_delete(g);
    remove(filename);
    return ok;
}

int main() {
    int nb_failures = 0;

    printf("=== Lancement des tests ===\n");

    // Exécuter tous les tests
    if (!test_game_load()) {
        fprintf(stderr, "ÉCHEC: test_game_load\n");
        nb_failures++;
    }

    if (!test_game_save()) {
        fprintf(stderr, "ÉCHEC: test_game_save\n");
        nb_failures++;
    }

    if (!test_empty_file()) {
        fprintf(stderr, "ÉCHEC: test_empty_file\n");
        nb_failures++;
    }

    if (!test_invalid_chars()) {
        fprintf(stderr, "ÉCHEC: test_invalid_chars\n");
        nb_failures++;
    }

    if (!test_missing_data()) {
        fprintf(stderr, "ÉCHEC: test_missing_data\n");
        nb_failures++;
    }

    if (!test_invalid_metadata()) {
        fprintf(stderr, "ÉCHEC: test_invalid_metadata\n");
        nb_failures++;
    }

    // Résumé
    printf("\n=== Résultats finaux ===\n");
    printf("Tests réussis: %d\n", 6 - nb_failures);
    printf("Tests échoués: %d\n", nb_failures);

    return (nb_failures == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}