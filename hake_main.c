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
    struct merlus m[MAX_POINTS];

    int n = extract_W("merlu_age_poids(Feuil1).csv", age, W);
    if (n <= 0) {
       printf("Erreur d'ouverture ou fichier vide.\n");
       return 1;
    }
    for (int i = 0; i < n; i++) {
        //printf("Age: %f, W: %f\n", age[i], W[i]);
    }
    //printf("Nombre de points extraits : %d\n", n);
    compute_I(W, I, n);
    compute_GSI(age,GSI, n);
    compute_Cd(age,Cd, n);
    compute_G( W, age, G, n);
    compute_K(GSI, K, n); 
    compute_E(W, E, n);

    for (int i=0; i<n; i++){
        m[i] = (struct merlus){ W[i], age[i], I[i], E[i], G[i], GSI[i], K[i], Cd[i], 0.0};
    } 
    printf("I = %f, Cd = %f, dt = %d\n", m[1].I, m[1].Cd, dt);

    for (int i = 0; i < n; i++) {
        //printf("GSI[%d] = %f, Cd[%d] = %f\n", i, GSI[i], i, Cd[i]);
    }
    //juste G GSI K sont pas défini pour le premier point car ils dépendent de i-1, est ce qu'on fait commencer l'équadiff 
    //a i=1 ou alors on met tout a 0 pour i=-1?
    
    
    //C[0] = C0; // je me rappelle plus les autres variables on aplus besoin de les redef dcp ?
    //for (int i = 0; i < n - 1; i++) {
        //C[i+1] = concentrat_diff(C[i], &m[i], &m[i+1], 1]);
    //}
     //for (int i = 0; i < n; i++) {
    //m[i] = (struct merlus){age[i], W[i], I[i], E[i], G[i], K[i], Cd[i], 0.0};
    
    
    double C0 = 0.0; // je me rappelle plus les autres variables on aplus besoin de les redef dcp ?
    m[0].C = C0; // Initial concentration
    for (int i = 0; i < n - 1; i++) {
        double c= m[i].C;
        int pas= (int)round((m[i+1].age - m[i].age) / dt); // Calculate the number of steps based on age difference and dt
        for (int j = 0; j < pas; j++) { // Assuming dt = 1 year
           c = concentration_diff(c, &m[i], m[i+1].G); // Update concentration using the differential equation
        }
        m[i + 1].C = c; // Update the next concentration
        printf("age %f : C = %f\n", m[i+1].age, m[i+1].C);
    }
    return 0;
}
