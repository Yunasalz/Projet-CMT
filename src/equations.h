#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#define MAX_POINTS 10000
#define alpha (0.8)
#define beta (-0.2)
#define gamma (0.066)
#define phi (0.0029)
#define Q ((0.59+0.12)/2)
#define Ixm (0.1312)
#define f (0.786)
#define GSI_adulte  (0.0663)
#define GSI_juv (0.0028)
#define mature_age (5) //femelles=6/7 ans et males 4 ans
#define teen_age (1)
#define adult_age (3)
#define dt (1.0/365.0) //years
#define C0 (0.0) // Initial concentration

struct hake {
    double W;
    double age;
    double I;
    double E;
    double G;
    double GSI;
    double K;
    double Cd;
    double C;
};

int extract_W(const char *nom_fichier, double age[], double W[]);
void compute_I(const double W[], double I[], int n);
void compute_G(const double W[], const double age[], double G[], int n);
void compute_GSI(const double age[], double GSI[], int n); // je comprend pas ou elle est elle ?
void compute_K(const double GSI[], double K[], int n);
void compute_E(const double W[], const double temperature, double E[], int n);
int extract_Cd(const char *name_file ,double *cd_juv, double *cd_teen, double *cd_adult);
void compute_Cd( const double age[], const int n,double Cd[], double cd_juv, double cd_teen, double cd_adult);
double concentration_diff(double C, const struct hake *h, double G);

//risk assessment
//TRV=1.3 %ug/kg/semaine
//W_child=20 %kg
//W_woman=65
//W_man=80
//r


