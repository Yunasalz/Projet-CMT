#include <stdio.h>
#include <math.h>

double calculer_pas_euler(double C0, double W, double I, double Cd, 
                          double alpha, double E, double G, double K, double dt) {
    // Est-ce qu'on aurait devrait pas mettre direct ici juste C0 = 0 ??
    // Équation différentielle : dC/dt = (alpha * I * Cd) - (E + G + K) * C 
    double dCdt = (alpha * I * Cd) - (E + G + K) * C0;

    // Méthode d'Euler : C_n+1 = C_n + (dC/dt) * dt */
    double C_suivant = C0 + dCdt * dt;

    return C_suivant;
}