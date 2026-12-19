#include "complexe.h"
#include "FTVector.h"

#include <cmath>
#include <iostream>

using std::cos;
using std::sin;
using std::exp;
using std::abs;
using std::atan;

const double PI=4*atan(1);
// Validation de la DFT pour l'approximation polynomiale 
// trigonometrique d'une fonction periodique

Complexe f1(double x){
    double y = 3 + 2*cos(x) - sin(2*x);
    return Complexe(y);
}
Complexe f2(double x){
   return Complexe(exp(cos(x)));
}
Complexe f3(double x){
   return Complexe(abs(sin(x)));
}

// Fonction qui renvoie le polynome trigonometrique associe
// a la fonction f p-periodique
FTVector coef_F(int f, int N, double p){
    FTVector f_hat(N);
    double pas = p / N; // sur une fonction 2pi periodique
    
    if (f==1) {
        for (int i = 0; i < N; i++) {
            f_hat[i] = f1(pas*i) / Complexe(N);
        }
    }
    else if (f==2) {
        for (int i = 0; i < N; i++) {
            f_hat[i] = f2(pas*i) / Complexe(N);
        }
    }
    else if (f==3) {
        for (int i = 0; i < N; i++) {
            f_hat[i] = f3(pas*i) / Complexe(N);
        }
    }
    
    f_hat = f_hat.DFT();
    return f_hat;
}

// Fonction qui renvoie la valeur du polynome trigonometrique de degre N 
// associe au coef pour une fonction p-periodique et au point x
Complexe poly_trigo(const FTVector& coef, double p, double x){
    int N = coef.size();
    int M = (N-1)/2; 

    Complexe P;
    for (int k = -M; k < M+1; k++) { // TODO : mieux comprendre pouquoi on part de -M
        int j;
        if (k>=0) j = k;
        else j=k+N;

        double im = 2*PI*k*x / p;
        P += coef[j] * Complexe(cos(im),sin(im));
    }
    return P;
}

int main () {
    int N=15;

    FTVector coef1 = coef_F(1,N,2*PI);
    coef1.affiche();

    int nb_points=10;
    double pas = 1*PI / nb_points;
    for (int i = 0; i < nb_points; i++) {
        double x = i*pas;
        Complexe f_approx = poly_trigo(coef1,1*PI,x);
        double err = (f2(x)-f_approx).norm();
        std::cout << err << std::endl;
    }

    return 0;
}

