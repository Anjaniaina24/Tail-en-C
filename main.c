#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "liat.h"

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        fprintf(stderr, "Usage: %s [options] fichier\n", argv[0]);
        return 1;
    }

    if (argc > 1)
    {
        if (strcmp(argv[1], "--help") == 0)
        {
            afficher_help(argv[0]);
            return 0;
        }
        if (strcmp(argv[1], "--version") == 0)
        {
            afficher_version();
            return 0;
        }
    }

    char *tab = allocation();
    char *chemin = allocation();
    FILE *fichier = NULL;

    strcpy(chemin, argv[argc-1]);
    fichier = fopen(chemin, "r");

    if (fichier == NULL)
    {
        perror("Erreur d'ouverture du fichier");
        free(tab);
        free(chemin);
        return 1;
    }

    int nombre = 10;
    int nombreligne = compteurligne(fichier, tab);

    argument(argc, argv, chemin, fichier, nombreligne, nombre, tab);

    fclose(fichier);
    free(tab);
    free(chemin);

    return 0;
}
