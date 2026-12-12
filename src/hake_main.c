#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include "equations.h"


int main(int argc, char * argv[]) {

    double age[MAX_POINTS];
    double W[MAX_POINTS];
    double I[MAX_POINTS];
    double E[MAX_POINTS];
    double G[MAX_POINTS];
    double GSI[MAX_POINTS];
    double K[MAX_POINTS];
    double L[MAX_POINTS];
    double Cd[MAX_POINTS];
    struct hake h[MAX_POINTS];

    const char *regions[] = {"data/North_Atlantic_cd.csv", "data/West_Atlantic_cd.csv", "data/Southwest_Atlantic_cd.csv", "data/Southeast_Atlantic_cd.csv"};
    int n_regions = sizeof(regions) / sizeof(regions[0]);
    double temperatures[]={13.0, 10.0, 8.0, 18.0};

    int n_weight = extract_W("data/merlu_age_poids(Feuil1).csv", age, W);
    if (n_weight <= 0) {
       printf("Error opening or empty file.\n");
       return 1;
    }
    
    compute_I(W, I, n_weight);
    compute_G( W, age, G, n_weight);
    compute_GSI(age,GSI, n_weight);
    compute_K(GSI, K, n_weight); 
    compute_L(W, L, n_weight); 

    //Create results.csv
    FILE *f_out = fopen("results.csv", "w");
    if (f_out == NULL) {
        printf("Error while creating results.csv.\n");
        return 1;
    }
    fprintf(f_out, "region;temperature;age;W;I;E;G;GSI;K;L;Cd;C\n");

    // Loop through each region
    for (int r = 0; r < n_regions; r++) {
        double cd_juv=0.0, cd_teen=0.0, cd_adult=0.0;
        if (extract_Cd(regions[r], &cd_juv, &cd_teen, &cd_adult) != 0) {
            printf("Error opening or empty file %s.\n", regions[r]);
            fclose(f_out);
            return 1;
        }
        compute_E(W, temperatures[r], E, n_weight);
        compute_Cd(age,n_weight,Cd, cd_juv, cd_teen, cd_adult);
        for (int k=0; k<n_weight; k++){
            h[k] = (struct hake){ W[k], age[k], I[k], E[k], G[k], GSI[k], K[k], L[k], Cd[k], 0.0};} // Initialize hake struct with computed values
        for (int i = 0; i < n_weight - 1; i++) {
            double c= h[i].C;
            int pas= (int)round((h[i+1].age - h[i].age) / dt); // Calculate the number of steps based on age difference and dt
            for (int j = 0; j < pas; j++) { 
                c= concentration_diff(c, &h[i], h[i+1].G);
            } 
            h[i + 1].C = c;}// Update concentration using the differential equation
        for (int j=0; j<n_weight; j++){
            fprintf(f_out, "%s;%f;%f;%f;%f;%f;%f;%f;%f;%f,%f;%f\n", regions[r], temperatures[r], h[j].age, h[j].W, h[j].I, h[j].E, h[j].G, h[j].GSI, h[j].K, h[j].L, h[j].Cd, h[j].C);
        }}// Write results to results.csv

    fclose(f_out);    
    return 0;}
    
