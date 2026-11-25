#include <stdio.h>
#include <math.h>
#define MAX_POINTS 1000000


int main (int argc, char *argv[]){
    
    FILE * file = fopen("merlu_age_poids(Feuil1)", "r");
    if (file == NULL) {
        printf("Erreur d'ouverture du fichier.\n");
        return 1;
    }
    double age[MAX_POINTS], W[MAX_POINTS];
    int n = 0;
    char ligne[300];

    while (fgets(ligne, 100, file) != NULL) {
        if (n >= longueur) break; //definir longueur en paramètre ou alors programme

    fgets(ligne, sizeof(ligne), file); /* On saute la ligne d'en-tête */
    int k = 0;
    while (ligne[k] != ';') k++;
        age[n] = atof(ligne);
        W[n] = atof(ligne + k + 1);
        n = n + 1;
    fclose(file);

    double alpha = 0.8;
    double beta = 0.2;
    double gamma = 0.066;
    double gsi= 0;
    double temperature= 0;
    double phi = 0.0029;
    double Q = (0.59+0.12)/2;
    double K= Q*gsi/365;
    double Ixm= 0.1312;
    double f=0.786;
    // il faut importer les poids avant etc 
    double I[MAX_POINTS];
    for (int i=0; i<n; i++){
        I[i] = Ixm * f * pow(W[i], 2.0/3.0);
    }
    return I;


}
