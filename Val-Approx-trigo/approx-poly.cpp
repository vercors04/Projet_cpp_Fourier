#include "../complexe.h"
#include "../FTVector.h"

#include <cmath>
#include <iostream>
#include <vector>
#include <fstream>

using std::cos;
using std::sin;
using std::exp;
using std::abs;
using std::sqrt;
using std::atan;
using std::vector;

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

    int nb_points=1000;

    // ==== Test sur la fonction f1 ====
    vector<double> errorL2_f1;
    double periode_f1 = 2.0*PI;
    double pas1 = periode_f1 / nb_points;

    for (int N = 4; N < 21; N++) {
        double err_carre_sum = 0.0;
        FTVector coef = coef_F(1,N,periode_f1);
        for (int i = 0; i < nb_points; i++) {
            double x = i*pas1;
            Complexe f_approx = poly_trigo(coef,periode_f1,x);
            double err = (f1(x)-f_approx).norm();
            err_carre_sum += err*err;
        }
        errorL2_f1.push_back(sqrt(pas1*err_carre_sum));
    }
    // Impression des resultats
    std::ofstream fichier1("dat/func1.dat");
    if (!fichier1) {
        std::cerr << "Erreur lors de l'ouverture du fichier." << std::endl;
        return 1;
    }
    for (std::size_t i = 0; i < errorL2_f1.size(); i++) {
        fichier1 << i + 4 << " " << errorL2_f1[i] << "\n";
    }
    fichier1.close();

    // ==== Test sur la fonction f2 ====
    vector<double> errorL2_f2;
    double periode_f2 = 2.0*PI;
    double pas2 = periode_f2 / nb_points;

    for (int N = 4; N < 36; N++) {
        double err_carre_sum = 0.0;
        FTVector coef = coef_F(2,N,periode_f2);
        for (int i = 0; i < nb_points; i++) {
            double x = i*pas2;
            Complexe f_approx = poly_trigo(coef,periode_f2,x);
            double err = (f2(x)-f_approx).norm();
            err_carre_sum += err*err;
        }
        errorL2_f2.push_back(sqrt(pas2*err_carre_sum));
    }
    // Impression des resultats
    std::ofstream fichier2("dat/func2.dat");
    if (!fichier2) {
        std::cerr << "Erreur lors de l'ouverture du fichier." << std::endl;
        return 1;
    }
    for (std::size_t i = 0; i < errorL2_f2.size(); i++) {
        fichier2 << i + 4 << " " << errorL2_f2[i] << "\n";
    }
    fichier2.close();

    // ==== Test sur la fonction f3 ====
    vector<double> errorL2_f3;
    double periode_f3 = PI;
    double pas3 = periode_f3 / nb_points;

    for (int N = 4; N < 512; N++) {
        double err_carre_sum = 0.0;
        FTVector coef = coef_F(3,N,periode_f3);
        for (int i = 0; i < nb_points; i++) {
            double x = i*pas3;
            Complexe f_approx = poly_trigo(coef,periode_f3,x);
            double err = (f3(x)-f_approx).norm();
            err_carre_sum += err*err;
        }
        errorL2_f3.push_back(sqrt(pas3*err_carre_sum));
    }
    // Impression des resultats
    std::ofstream fichier3("dat/func3.dat");
    if (!fichier3) {
        std::cerr << "Erreur lors de l'ouverture du fichier." << std::endl;
        return 1;
    }
    for (std::size_t i = 0; i < errorL2_f3.size(); i++) {
        fichier3 << i + 4 << " " << errorL2_f3[i] << "\n";
    }
    fichier3.close();

    return 0;
}

