#include <stdio.h>
#include <math.h>
#define MAX_POINTS 1000000


int main (int argc, char *argv[]){

    double alpha = 0.8;
    double beta = 0.2;
    double gamma = 0.066;
    double gsi= 0;
    double temperature= 0;
    double phi = 0.0029;
    double Q = (0.59+0.12)/2;
    double K= Q*gsi/365;
    double Ixm= 0.1312;
    double f=0.786;
    // il faut importer les poids avant etc 
    double I[MAX_POINTS];
    for (int i=0; i<n; i++){
        I[i] = Ixm * f * pow(W[i], 2.0/3.0);
    }
    return I;


}
