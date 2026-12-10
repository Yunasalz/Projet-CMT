#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include "equations.h"


//a mettre structure sur.h, et calculer toutes les vaurs pour les differents temps ? , a quoi ca nous sert dans notre code ?

//js plus où on voulait mettre le main mais dcp ça c'est là pour le moment

    //C est en microgrammes par g qui est egale à mg par kg
int main(int argc, char * argv[]) {

    double age[MAX_POINTS];
    double W[MAX_POINTS];
    double I[MAX_POINTS];
    double E[MAX_POINTS];
    double G[MAX_POINTS];
    double GSI[MAX_POINTS];
    double E[MAX_POINTS];
    double K[MAX_POINTS];
    double Cd[MAX_POINTS];
    struct hake h[MAX_POINTS];

    const char *regions[] = {"Bay_of_Biscay_cd.csv", "West_atlantic_cd.csv", "Patagonia_cd.csv", "South_africa_cd.csv"};
    int n_regions = sizeof(regions) / sizeof(regions[0]);
    double temperatures[]={13.0, 10.0, 10.0, 18.0};

    int n_weight = extract_W("merlu_age_poids(Feuil1).csv", age, W);
    if (n_weight <= 0) {
       printf("Erreur d'ouverture ou fichier vide.\n");
       return 1;
    }
    
    compute_I(W, I, n_weight);
    compute_G( W, age, G, n_weight);
    compute_GSI(age,GSI, n_weight);
    compute_K(GSI, K, n_weight); 

    FILE *f_out = fopen("results.csv", "w");
    if (f_out == NULL) {
        printf("Erreur lors de la creation de resultats.csv.\n");
        return 1;
    }
    fprintf(f_out, "region;temperature;age;W;I;G;GSI;E;K;Cd;C\n");

    for (int r = 0; r < n_regions; r++) {
        double cd_juv=0.0, cd_teen=0.0, cd_adult=0.0;
        if (extract_Cd(regions[r], &cd_juv, &cd_teen, &cd_adult) != 0) {
            printf("Erreur d'ouverture ou fichier vide pour %s.\n", regions[r]);
            fclose(f_out);
            return 1;
        }
        extract_Cd(regions[r], &cd_juv, &cd_teen, &cd_adult);
        compute_E(W, temperatures[r], E, n_weight);
        compute_Cd(age,Cd, n_weight, cd_juv, cd_teen, cd_adult);
        for (int k=0; k<n_weight; k++){
            h[k] = (struct hake){ W[k], age[k], I[k], E[k], G[k], GSI[k], K[k], Cd[k], 0.0};} 
        for (int i = 0; i < n_weight - 1; i++) {
            double c= h[i].C;
            int pas= (int)round((h[i+1].age - h[i].age) / dt); // Calculate the number of steps based on age difference and dt
            for (int j = 0; j < pas; j++) { // Assuming dt = 1 year
                c= concentration_diff(c, &h[i], h[i+1].G);
            } // Update concentration using the differential equation}
            h[i + 1].C = c;}
        for (int j=0; j<n_weight; j++){
            fprintf(f_out, "%s;%f;%f;%f;%f;%f;%f;%f;%f;%f;%f\n", regions[r], temperatures[r], h[j].age, h[j].W, h[j].I, h[j].G, h[j].GSI, h[j].E, h[j].K, h[j].Cd, h[j].C);
        }}
    fclose(f_out);    
    return 0;}
    //C est en microgrammes par g qui est egale à mg par kg}
