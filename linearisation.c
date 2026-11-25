#include <stdio.h>
#include <stdlib.h>

#define MAX_POINTS 10000000

/* Interpolation linéaire : renvoie le poids estimé à l'âge x */
double interpoler(double age[], double poids[], int nombre_lignes, double x)
{
    for (int i = 0; i < n - 1; i++) {
        if (x >= age[i] && x <= age[i + 1]) {
            double t = (x - age[i]) / (age[i + 1] - age[i]);
            return poids[i] + t * (poids[i + 1] - poids[i]);
        }
    }
    return -1.0; /* x en dehors des données */
}

