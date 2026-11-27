#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#define MAX_POINTS 1000000 
#define alpha (0.8)
#define beta (0.2)
#define gamma (0.066)
#define phi (0.0029)
#define Q ((0.59+0.12)/2)
#define temperature (15)
#define Ixm (0.1312)
#define f (0.786)

int extract_W(const char *nom_fichier, double age[], double W[]);
void compute_I(const double W[], double I[], int n);
void compute_G(const double W[], double G[], int n);
void compute_Gsi(const double W[], double Gsi[], int n);
void compute_K(const double Gsi[], double K[], int n);
void compute_E(const double W[], double E[], int n);
void compute_G(const double W[], double G[], int n);


//int extraire_W(); paramètres à mettre dedans ?????


    //double gsi= 0;
    
    //double K= Q*gsi/365;
   
    // il faut importer les poids avant etc 
    
