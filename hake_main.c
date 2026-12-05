#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include "equations.h"


//a mettre structure sur.h, et calculer toutes les vaurs pour les differents temps ? , a quoi ca nous sert dans notre code ?

//js plus où on voulait mettre le main mais dcp ça c'est là pour le moment
int main(int argc, char * argv[]) {
    double age[MAX_POINTS];
    double W[MAX_POINTS];
    double I[MAX_POINTS];
    double G[MAX_POINTS];
    double GSI[MAX_POINTS];
    double E[MAX_POINTS];
    double K[MAX_POINTS];
    double Cd[MAX_POINTS];
    struct hake h[MAX_POINTS];

    int n = extract_W("merlu_age_poids(Feuil1).csv", age, W);
    if (n <= 0) {
       printf("Erreur d'ouverture ou fichier vide.\n");
       return 1;
    }

    compute_I(W, I, n);
    compute_G( W, age, G, n);
    compute_GSI(age,GSI, n);
    compute_E(W, E, n);
    compute_K(GSI, K, n); 
    compute_Cd(age,Cd, n);
    for (int i=0; i<n; i++){
        h[i] = (struct hake){ W[i], age[i], I[i], E[i], G[i], GSI[i], K[i], Cd[i], 0.0};
    } 

    for (int i = 0; i < n - 1; i++) {
        double c= h[i].C;
        int pas= (int)round((h[i+1].age - h[i].age) / dt); // Calculate the number of steps based on age difference and dt
        for (int j = 0; j < pas; j++) { // Assuming dt = 1 year
           c= concentration_diff(c, &h[i], h[i+1].G); // Update concentration using the differential equation
        }
        h[i + 1].C = c; // Update the next concentration
        //printf("age %f : C = %f\n", h[i+1].age, h[i+1].C);
    }
    printf("age;W;I;G;GSI;E;K;Cd;C\n"); // je tente ca pour voir si ça rempli correctement le txt
    for (int i = 0; i < n; i++) {
        printf("%f;%f;%f;%f;%f;%f;%f;%f;%f\n", h[i].age, h[i].W, h[i].I, h[i].G, h[i].GSI, h[i].E, h[i].K, h[i].Cd, h[i].C);
    }
    return 0;
    //C est en microgrammes par g qui est egale à mg par kg
}
