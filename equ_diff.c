#include <stdio.h>
#include <math.h>

double concent_Hg(double t, double C0, double loss_rate, double E, double I, double alpha) {
    if (loss_rate == 0) return 0;
    return C0 * exp(-loss_rate * t) + (alpha * I) / loss_rate * (1 - exp(-loss_rate * t));
}