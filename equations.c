#include <stdio.h>
#include <math.h>

int main (int argc, char *argv[]){
    FILE * fileToRead = fopen("merlu_age_poids(Feuil1)", "r");
    fread();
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
    // il faut importer les poids avant etc et appeler la fonction linéarisation
    double I =
    for (int i=0; i<len(W+1); i++){
        I[i] = Ixm * f * pow(W[i], 2.0/3.0);

    }


}
