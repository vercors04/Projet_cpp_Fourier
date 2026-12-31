#include "df.h"
#include "../FTVector.h"

#include <cmath>

// Schema : (-u_{j+1} + 2u_j - u_{j-1})/h^2 = f_j avec h=L/N
std::vector<double> dim1DF(Complexe (*f)(double), int N, double L){
    double h = L/N;
    std::vector<double> b(N), d(N), u(N);
    for (int j = 0; j < N; j++) b[j] = h*h*f(j*h).real();

    // Descente
    d[1] = 2;
    for (int j = 2; j < N; j++) {
        d[j] = 2 - 1/d[j-1];
        b[j] += b[j-1]/d[j-1];
    }

    // Remontee
    u[0] = 0;
    u[N-1] = b[N-1]/d[N-1];
    for (int j = N-2; j > 0; j--) u[j] = (b[j] + u[j+1])/d[j];

    double moy = 0;
    for (int j = 0; j < N; j++) moy += u[j]/N;
    for (int j = 0; j < N; j++) u[j] -= moy;
    return u;
}

// mm chema en dimension 2 en utilisan la FFT (comme dim2)
std::vector<std::vector<double>> dim2DF(Complexe (*f)(double,double), int N, double L){
    const double PI = 4*std::atan(1);
    double h = L/N;
    std::vector<FTVector> F(N, FTVector(N)), FT(N, FTVector(N)); // FT est la transposee de F
    std::vector<std::vector<double>> u(N, std::vector<double>(N));

    // FFT sur les lignes
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) F[i][j] = f(i*h, j*h);
        F[i] = F[i].FFT();
    }

    // Sur les colonnes : FFT, division, FFT inverse
    for (int l = 0; l < N; l++) {
        for (int k = 0; k < N; k++) FT[l][k] = F[k][l];
        FT[l] = FT[l].FFT();
        for (int k = 0; k < N; k++) {
            double sk = std::sin(PI*k/N), sl = std::sin(PI*l/N);
            if (k == 0 && l == 0) FT[l][k] = Complexe(0.0);
            else FT[l][k] = FT[l][k] / Complexe(4/(h*h) * (sk*sk + sl*sl));
        }
        FT[l] = FT[l].FFTinv();
    }

    // FFT inverse sur les lignes
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) F[i][j] = FT[j][i];
        F[i] = F[i].FFTinv();
        for (int j = 0; j < N; j++) u[i][j] = F[i][j].real();
    }
    return u;
}
