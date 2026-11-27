#include <stdio.h>
#include <math.h>
#define MAX_POINTS 1000000
#include <stdlib.h>
#include "equations.h"

//int n = extraire_W("merlu_age_poids(Feuil1).csv", age, W); a ajouter dans le main
int extract_W(const char *nom_fichier, double age[], double W[]) {
    FILE *file = fopen(nom_fichier, "r");
    if (file == NULL) {
        printf("Erreur d'ouverture du fichier.\n");
        return 1;
    }
    int n = 0;
    char line[300];
    int length = sizeof(file[0]);
    while (fgets(line, 100, file) != NULL) {
        if (n >= length) break; //definir longueur en paramètre ou alors programme
        fgets(line, sizeof(line), file); 
        while (int k=0;line[k] != ';'; k++){
            age[n] = atof(line);
            W[n] = atof(line + k + 1);
            n = n + 1;
        }

    fclose(file);
    return n;
 }}

 void compute_I(const double W[], double I[], int n) {
    for (int i=0; i<n; i++){
        I[i] = Ixm * f * pow(W[i], 2.0/3.0);
    }
    printf("I[%d] = %f\n", n-1, I[n-1]);
 }

