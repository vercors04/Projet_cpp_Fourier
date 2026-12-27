#include "../FTVector.h"
#include "../complexe.h"

#include <cmath>
#include <iostream>
#include <stdexcept>
#include <vector>

using std::size_t;
using std::vector;

const double PI = 4*std::atan(1);

vector<double> dim1(Complexe (*f)(double), int N, double L){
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
        fj[N/2] = fj[N/2]/Complexe(PI*PI*N*N/(L*L)); // car d=4*PI2*(N/2)^2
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

    vector<double> u(N);
    for (size_t j = 0; j < N; j++) {
        u[j] = fj[j].real();
    }

    return u;
}


vector<vector<double>> dim2(Complexe (*f)(double,double), int Nx, int Ny, double Lx, double Ly){
    vector<FTVector> fj(Nx,FTVector(Ny));
    double LxNx=Lx/Nx, LyNy=Ly/Ny;
    for (size_t jx = 0; jx < Nx; jx++) {
        for (size_t jy = 0; jy < Ny; jy++) {
            fj[jx][jy]=f(jx*LxNx,jy*LyNy);
        }
    }

    { // Test de la condition en (0,0)
        double A=0.0;
        Complexe S;
        for (size_t jx = 0; jx < Nx; jx++) {
            for (size_t jy = 0; jy < Ny; jy++) {
                S += fj[jx][jy];
                A += fj[jx][jy].norm(); // car fj est reel pur donc norm -> abs
            }
        }

        if (S.norm() > A*1e-10) {
            throw std::invalid_argument("Erreur : la condition en k=0 n'est pas respectee");
        }
    }
    
    // Calcul de G
    for (size_t jx = 0; jx < Nx; jx++) {
        fj[jx] = fj[jx].FFT();
    }
    // Transposition
    vector<FTVector> fjT(Ny,FTVector(Nx));

    for (size_t jx = 0; jx < Nx; jx++) {
        for (size_t jy = 0; jy < Ny; jy++) {
            fjT[jy][jx]=fj[jx][jy];
        }
    }
    // Calcul de F
    for (size_t jy = 0; jy < Ny; jy++) {
        fjT[jy] = fjT[jy].FFT();
    }
    
    // Calcul de U
    double d1 = 4*PI*PI/(Lx*Lx);
    double d2 = 4*PI*PI/(Ly*Ly);
    fjT[0][0]=Complexe(0.0);
    for (size_t jy = 0; jy < Ny; ++jy) {
        double l = (double)jy;
        if (jy > (Ny - 1) / 2) l = (double)jy - (double)Ny;

        for (size_t jx = 0; jx < Nx; ++jx) {
            if (jy == 0 && jx == 0) {
                continue;
            }
            double k = (double)jx;
            if (jx > (Nx - 1) / 2) k = (double)jx - (double)Nx;
            double d3 = d1 * k*k + d2 * l*l;
            fjT[jy][jx] =fjT[jy][jx] / Complexe(d3);
        }
    }

    // Calcul de u_tilde
    for (size_t jy = 0; jy < Ny; ++jy) {
        fjT[jy] = fjT[jy].FFTinv();
    }
    // Transposition
    for (size_t jy = 0; jy < Ny; ++jy) {
        for (size_t jx = 0; jx < Nx; ++jx) {
            fj[jx][jy]=fjT[jy][jx];
        }
    }
    //Calcul de u_tilde
    for (size_t jx = 0; jx < Nx; ++jx) {
        fj[jx] = fj[jx].FFTinv();
    }

    {// Verification que Im(u_tilde)=0
        double maxIm = fj[0][0].imag();
        double uinf = fj[0][0].norm();
        for (size_t jx = 0; jx < Nx; ++jx) {
            for (size_t jy = 0; jy < Ny; ++jy) {
                if (maxIm < fj[jx][jy].imag()) maxIm = fj[jx][jy].imag();
                if (uinf < fj[jx][jy].norm()) uinf = fj[jx][jy].norm();
            }
        }
        if (maxIm > uinf*1e-10){
            throw std::invalid_argument("Erreur : La partie Imaginaire de u_tilde n'est pas nulle.");
        }
    }

    vector<vector<double>> u(Nx,vector<double>(Ny));
    for (size_t jx = 0; jx < Nx; ++jx) {
        for (size_t jy = 0; jy < Ny; ++jy) {
            u[jx][jy] = fj[jx][jy].real();
        }
    }

    return u;
}
