#include "../FTVector.h"
#include "../complexe.h"

#include <cmath>
#include <iostream>
#include <stdexcept>
#include <vector>

using std::size_t;

const double PI = 4*std::atan(1);

std::vector<double> dim1(Complexe (*f)(double), int N, double L){
    // L=periode de la fonction f
    FTVector fj(N);
    double LN=L/N;
    for (size_t j = 0; j < N; j++) {
        fj[j] = f(j*LN);
    }

    { // Test de la condition en k=0 (F_0=0)
        double A=0.0;
        Complexe S;
        for (size_t j = 0; j < N; j++) {
            S += fj[j];
            A += fj[j].norm(); // car fj est reel pur donc norm -> abs
        }

        if (S.norm() > A*1e-10) {
            throw std::invalid_argument("Erreur : la condition en k=0 n'est pas respectee");
        }
    }

    fj = fj.FFT(); // Calcul de F

    // Calcul de U
    double d1 = 4*PI*PI/(L*L);
    fj[0] = Complexe(0.0);
    for (size_t k = 1; k <= (N-1)/2; k++) {
        Complexe d2(d1*k*k);
        fj[k] = fj[k]/d2;
        fj[N-k] = fj[N-k]/d2; // car \tilde{k}=-k en N-k
    }

    if (N%2==0) {
        fj[N/2] = fj[N/2]/Complexe(PI*PI*N*N); // car d=4*PI2*(N/2)^2
    }

    // Calcul de u_tilde
    fj = fj.FFTinv();

    {// Verification que Im(u_tilde)=0
        double maxIm = fj[0].imag();
        double uinf = fj[0].norm();
        for (size_t j = 1; j < N; j++) {
            if (maxIm < fj[j].imag()) maxIm = fj[j].imag();
            if (uinf < fj[j].norm()) uinf = fj[j].norm();
        }
        if (maxIm > uinf*1e-10){
            throw std::invalid_argument("Erreur : La partie Imaginaire de u_tilde n'est pas nulle.");
        }
    }

    std::vector<double> u(N);
    for (size_t j = 0; j < N; j++) {
        u[j] = fj[j].real();
    }

    return u;
}
