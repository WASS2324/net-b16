#include <stdio.h>
#include <stdlib.h>

int comparer_caractaire(char *tab, char *tab2) {
    int i = 0;

    while (tab[i] != '\0' && tab2[i] != '\0') {
        if (tab[i] != tab2[i]) {
            fprintf(stderr, "Erreur : le caractère n'est pas dummy\n");
            return EXIT_FAILURE;
        }
        i++;
    }

    if (tab[i] != '\0' || tab2[i] != '\0') {
        fprintf(stderr, "Le caractère rentré n'est pas dummy !\n");
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}

int test_dummy() {
    return EXIT_SUCCESS;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Erreur : il faut passer exactement un argument (le nom du test).\n");
        return EXIT_FAILURE;
    }

    char *dummy = "dummy"; 
    if (comparer_caractaire(argv[1], dummy) == EXIT_SUCCESS) {
        return test_dummy();
    } else {
        fprintf(stderr, "Erreur : test inconnu '%s'.\n", argv[1]);
        return EXIT_FAILURE;
    }
}



