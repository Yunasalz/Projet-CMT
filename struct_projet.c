#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include "equations.h"

struct merlus {
    double W;
    double t;
    double E;
    double G;
    double I;
    
};

//js plus où on voulait mettre le main mais dcp ça c'est là pour le moment
int main() {
    double age[MAX_POINTS];
    double W[MAX_POINTS];
    double I[MAX_POINTS];
    double G[MAX_POINTS];
    double GSI[MAX_POINTS];
    double E[MAX_POINTS];
    double K[MAX_POINTS];
    double C[MAX_POINTS];

    int n = extract_W("merlu_age_poids(Feuil1).csv", age, W);
    if (n <= 0) {
        printf("Erreur d'ouverture ou fichier vide.\n");
        return 1;
    }
    double age[MAX_POINTS], W[MAX_POINTS], I[MAX_POINTS], GSI[MAX_POINTS], K[MAX_POINTS], E[MAX_POINTS];
    int n = extract_W("merlu_age_poids(Feuil1).csv", age, W);
    compute_I(W, I, n);
    compute_G(age, W, G, n);
    compute_K(compute_G, K, n); 
    compute_E(W, E, n);
    
    C[0] = 0.0; // je me rappelle plus les autres variables on aplus besoin de les redef dcp ?
    for (int i = 0; i < n - 1; i++) {
        C[i+1] = concentrat_diff(C[i], W[i], I[i], Cd, alpha, E[i], G[i], K[i], dt);
    }
}