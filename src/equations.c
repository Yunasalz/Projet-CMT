#include <stdio.h>
#include <math.h>
#define MAX_POINTS 10000
#include <stdlib.h>
#include "equations.h"

//int n = extraire_W("merlu_age_poids(Feuil1).csv", age, W); a ajouter dans le main
int extract_W(const char *nom_fichier, double age[], double W[]) {
    FILE *file = fopen(nom_fichier, "r");
    if (file == NULL) {
        printf("Erreur d'ouverture du fichier.\n");
        return -1;
    }
    int n = 0;
    char line[300];
    
    while (fgets(line, sizeof(line), file) != NULL) {
        if (n >= MAX_POINTS) break; 
        if (sscanf(line, "%lf;%lf", &age[n], &W[n]) == 2) {
            n++;
        }
    }
    fclose(file);
    return n;
}

void compute_I(const double W[], double I[], int n) {
    for (int i=0; i<n; i++){
        I[i] = Ixm * f * pow(W[i], 2.0/3.0);
    }}
    //printf("I[%d] = %f\n", n-1, I[n-1]); pour vérif
void compute_GSI(const double age[], double GSI[], int n) {
    for (int i=0; i<n; i++){
        if (age[i]<mature_age){
            GSI[i] = GSI_juv; }
        else {
            GSI[i] = GSI_adulte; }
        }
}
    //printf("GSI[%d] = %f\n", n-1, GSI[n-1]); pour vérif
void compute_G(const double W[], const double age[], double G[], int n) {
    G[0] = 0.0; 
    for (int i=1; i<n; i++){
      G[i] = (log(W[i]) - log(W[i-1])) / (age[i] - age[i-1]); 
    }}
    //printf("G[%d] = %f\n", n-1, G[n-1]); pour vérif
//}
void compute_K(const double GSI[], double K[], int n) {
    for (int i=0; i<n; i++){
        K[i] = (Q * GSI[i])/365.0;
    }}
    //printf("K[%d] = %f\n", n-1, K[n-1]); pour vérif
//}
void compute_E(const double W[], const double temperature,double E[], int n){
     for (int i=0; i<n; i++){
        E[i] = phi * pow(W[i], beta) * exp(gamma * temperature);
    }}
    //printf("E[%d] = %f\n", n-1, E[n-1]); pour vérif
//}
int extract_Cd(const char *name_file, double *cd_juv, double *cd_teen, double *cd_adulte) {
    FILE *file = fopen(name_file, "r");
    if (file == NULL) {
        return -1;
    }
    char line[300];
    double values[3];
    int n = 0;
    while (fgets(line, sizeof(line), file) != NULL && n < 3) {
        if (sscanf(line, "%lf", &values[n]) == 1) {
            n++;
        }
    }
    fclose(file);
    if (n < 3) {
        return -1;
    }
    *cd_juv = values[0];
    *cd_teen = values[1];
    *cd_adulte = values[2];
    return 0;
  
}

void compute_Cd( const double age[], const int n,double Cd[], double cd_juv, double cd_teen, double cd_adult) {
    for (int i=0; i<n; i++){
        if (age[i]<teen_age){
            Cd[i] = cd_juv; }
        else if (age[i]<adult_age){
            Cd[i] = cd_teen; }
        else {
            Cd[i] = cd_adult; }
        }
}

    


