#ifndef LIAT_H
#define LIAT_H

#include <stdio.h>

char* allocation(void);
int compteurligne(FILE *fichier, char *tab);
void tail_n(FILE* fichier, int nombreligne, int nombre, char *tab);
void tail_v(const char *chemin, FILE* fichier, int nombreligne, int nombre, char *tab);
void tail_c(FILE* fichier, int nombre);
void tail_f(const char *chemin, int nombre, char *tab);

void argument(int argc, char *argv[], const char *chemin, FILE* fichier, int nombreligne, int nombre, char *tab);
void afficher_version(void);
void afficher_help(const char *nom_programme);

#endif
