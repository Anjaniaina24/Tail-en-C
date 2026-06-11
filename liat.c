#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "liat.h"

#define TAILLE_BUFFER 1024
#define VERSION "1.0.0"

// ==================== FONCTIONS UTILITAIRES ====================

char* allocation(void)
{
    char *tab = malloc(TAILLE_BUFFER);
    if (tab == NULL)
    {
        fprintf(stderr, "Erreur d'allocation mémoire\n");
        exit(1);
    }
    return tab;
}

int compteurligne(FILE *fichier, char *tab)
{
    int count = 0;
    rewind(fichier);

    while (fgets(tab, TAILLE_BUFFER, fichier) != NULL)
    {
        count++;
    }
    rewind(fichier);
    return count;
}

// ==================== TAIL FONCTIONS ====================

void tail_n(FILE* fichier, int nombreligne, int nombre, char *tab)
{
    int i = 0;
    rewind(fichier);

    while (fgets(tab, TAILLE_BUFFER, fichier) != NULL)
    {
        if (i >= nombreligne - nombre)
        {
            printf("%s", tab);
        }
        i++;
    }
}

void tail_v(const char *chemin, FILE* fichier, int nombreligne, int nombre, char *tab)
{
    printf("==> %s <==\n", chemin);
    tail_n(fichier, nombreligne, nombre, tab);
}

void tail_c(FILE* fichier, int nombre)
{
    int c;
    long total_caracteres = 0;
    rewind(fichier);

    while ((c = fgetc(fichier)) != EOF)
        total_caracteres++;

    rewind(fichier);

    long debut = (total_caracteres > nombre) ? total_caracteres - nombre : 0;
    long position = 0;

    while ((c = fgetc(fichier)) != EOF)
    {
        if (position >= debut)
            putchar(c);
        position++;
    }
}

void tail_f(const char *chemin, int nombre, char *tab)
{
    while (1)
    {
        FILE *fichier = fopen(chemin, "r");
        if (fichier == NULL)
        {
            perror("Erreur d'ouverture du fichier");
            exit(1);
        }

        int n = compteurligne(fichier, tab);
        tail_n(fichier, n, nombre, tab);

        fclose(fichier);
        system("sleep 1 && clear");  
    }
}

// ==================== HELP & VERSION ====================

void afficher_version(void)
{
    printf("liat (version maison de tail) %s\n", VERSION);
    printf("Développé en C - Ny Aina Nirina\n");
}

void afficher_help(const char *nom_programme)
{
    printf("Utilisation : %s [OPTION]... [FICHIER]\n", nom_programme);
    printf("Afficher les 10 dernières lignes de chaque FICHIER.\n\n");
    printf("Options :\n");
    printf("  -n N     afficher les N dernières lignes\n");
    printf("  -c N     afficher les N derniers caractères\n");
    printf("  -f       suivre le fichier en continu (comme tail -f)\n");
    printf("  -v       toujours afficher l'en-tête du nom de fichier\n");
    printf("  --help     afficher l'aide et quitter\n");
    printf("  --version  afficher la version et quitter\n\n");
}

// ==================== GESTION DES ARGUMENTS ====================

void argument(int argc, char *argv[], const char *chemin, FILE* fichier, int nombreligne, int nombre, char *tab)
{
    int i = 1;
    int verbose = 0;

    while (i < argc)
    {
        if (strcmp(argv[i], "-n") == 0 && i+1 < argc)
        {
            nombre = atoi(argv[++i]);
            tail_n(fichier, nombreligne, nombre, tab);
        }
        else if (strcmp(argv[i], "-c") == 0 && i+1 < argc)
        {
            nombre = atoi(argv[++i]);
            tail_c(fichier, nombre);
        }
        else if (strcmp(argv[i], "-f") == 0)
        {
            tail_f(chemin, nombre, tab);
            return; 
        }
        else if (strcmp(argv[i], "-v") == 0)
        {
            verbose = 1;
        }
        i++;
    }

    if (verbose)
        tail_v(chemin, fichier, nombreligne, nombre, tab);
    else if (argc == 2 || argv[1][0] != '-') 
        tail_n(fichier, nombreligne, nombre, tab);
}
