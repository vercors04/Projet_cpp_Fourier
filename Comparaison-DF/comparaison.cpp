// Compare le solveur spectral et les differences finies a la solution exacte (fonction 3 en 1D, fonction 6 en 2D)

#include "df.h"
#include "../Application-Poisson/fonctions.h"
#include "../Application-Poisson/spectral.h"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <vector>

int main () {
    const double L = 2*4*std::atan(1);
    std::ofstream erreurs("dat/Erreurs_df_1D.dat");

    // try/catch car pour certains N petits la condition en k=0 n'est pas respectee
    // fct 3
    for (int N = 4; N <= 256; N++) {
        try {
            std::vector<double> u = dim1(f3, N, L);
            std::vector<double> v = dim1DF(f3, N, L);

            double moy = 0.0;
            for (int j = 0; j < N; j++) moy += f3ex(j*L/N) / N;

            double errS = 0.0, errDF = 0.0;
            for (int j = 0; j < N; j++) {
                double uex = f3ex(j*L/N) - moy;
                errS = std::max(errS, std::abs(u[j] - uex));
                errDF = std::max(errDF, std::abs(v[j] - uex));
            }
            erreurs << N << " " << errS << " " << errDF << "\n";
        }
        catch (const std::invalid_argument& e) {
            std::cout << "N=" << N << " : " << e.what() << "\n";
        }
    }

    // Meme chose en dimension 2 (fct 6)
    std::ofstream erreurs2D("dat/Erreurs_df_2D.dat");
    for (int N = 4; N <= 64; N++) {
        try {
            std::vector<std::vector<double>> u = dim2(f6, N, N, L, L);
            std::vector<std::vector<double>> v = dim2DF(f6, N, L);

            double moy = 0.0;
            for (int i = 0; i < N; i++)
                for (int j = 0; j < N; j++) moy += f6ex(i*L/N, j*L/N) / (N*N);

            double errS = 0.0, errDF = 0.0;
            for (int i = 0; i < N; i++) {
                for (int j = 0; j < N; j++) {
                    double uex = f6ex(i*L/N, j*L/N) - moy;
                    errS = std::max(errS, std::abs(u[i][j] - uex));
                    errDF = std::max(errDF, std::abs(v[i][j] - uex));
                }
            }
            erreurs2D << N << " " << errS << " " << errDF << "\n";
        }
        catch (const std::invalid_argument& e) {
            std::cout << "2D, N=" << N << " : " << e.what() << "\n";
        }
    }

    return 0;
}
