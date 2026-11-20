#include <stdio.h>
#include <stdlib.h>

#define MAX_POINTS 10000000

/* Interpolation linéaire : renvoie le poids estimé à l'âge x */
double interpoler(double age[], double poids[], int n, double x)
{
    /* on cherche l'intervalle [age[i], age[i+1]] qui contient x */
    for (int i = 0; i < n - 1; i++) {
        if (x >= age[i] && x <= age[i + 1]) {
            double t = (x - age[i]) / (age[i + 1] - age[i]);
            return poids[i] + t * (poids[i + 1] - poids[i]);
        }
    }
    return -1.0; /* x en dehors des données */
}

int main(void)
{
    double age[MAX_POINTS], poids[MAX_POINTS];
    int n = 0;
    char ligne[256];//nombre au pif

    FILE *f = fopen("merlu_age_poids(Feuil1).csv", "r");
    if (f == NULL) {
        return 1;
    }

    fgets(ligne, sizeof(ligne), f); /* on saute la ligne d'en-tête */
    while (n < MAX_POINTS && fscanf(f, "%lf;%lf", &age[n], &poids[n]) == 2) { // on met 2 car si il arrive a lire 2 valuers, il incrément n 
        n++;
    }
    fclose(f);

    /* Fichier de sortie avec un pas fin (ici 0.1 an) */
    FILE *out = fopen("poids_linearises.csv", "w");
    if (out == NULL) {
        return 1;
    }
    fprintf(out, "age (ans);poids total (g)\n");

    double pas = 0.1;
    int nb_pas = (int)((age[n - 1] - age[0]) / pas + 0.5);
    for (int k = 0; k <= nb_pas; k++) {
        double x = age[0] + k * pas;
        fprintf(out, "%.2f;%.2f\n", x, interpoler(age, poids, n, x));
    }
    fclose(out);
    return 0;
}