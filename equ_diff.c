#include <stdio.h>
#include <math.h>
#include "equations.h"

double concentrat_diff(double C, const struct merlus *m, double G) {
double concentrat_diff(double C0, double I, double Cd, double E, double G, double K) {
    // pas mettre direct ici juste C0 = 0 ?? -> non plutôt le mettre dans main
    // Équation différentielle : dC/dt = (alpha * I * Cd) - (E + G + K) * C 
    double dCdt = (alpha * m->I * m->Cd) - (m->E + G + m->K) * C;
    // Euler -> C_n+1 = C_n + (dC/dt) * dt */
    double C_next = C + dCdt * dt;

    return C_next;
}
