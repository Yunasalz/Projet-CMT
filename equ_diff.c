#include <stdio.h>
#include <math.h>
#include "equations.h"

double concentrat_diff(double C0, double W, double I, double Cd, double alpha, double E, double G, double K, double dt) {
    // pas mettre direct ici juste C0 = 0 ?? -> non plutôt le mettre dans main
    // Équation différentielle : dC/dt = (alpha * I * Cd) - (E + G + K) * C 
    double dCdt = (alpha * I * Cd) - (E + G + K) * C0;
    // Euler -> C_n+1 = C_n + (dC/dt) * dt */
    double C_next = C0 + dCdt * dt;

    return C_next;
}
