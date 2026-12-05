#include <stdio.h>
#include <math.h>
#include "equations.h"

double concentration_diff(double C, const struct hake *h, double G) {
    // pas mettre direct ici juste C0 = 0 ?? -> non plutôt le mettre dans main
    // Équation différentielle : dC/dt = (alpha * I * Cd) - (E + G + K) * C 
    double dCdt = (alpha * h->I * h->Cd) - (h->E + G + h->K) * C;
    // Euler -> C_n+1 = C_n + (dC/dt) * dt */
    double C_next = C + dCdt * dt;

    return C_next;
}
