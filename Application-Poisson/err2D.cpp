// Calcule les erreur en fonction de N en dimension 2

#include "fonctions.h"
#include "spectral.h"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <vector>

int main () {
    const double PI = 4*std::atan(1);

    // Fonction 4
    double Lx = 1.0, Ly = 1.0;
    std::ofstream fichier4("dat/Erreur4.dat");
    for (int N = 4; N <= 40; N++) {
        std::vector<std::vector<double>> u = dim2(f4, N, N, Lx, Ly);

        double moy = 0.0;
        for (int jx = 0; jx < N; jx++) {
            for (int jy = 0; jy < N; jy++) {
                moy += f4ex(jx*Lx/N, jy*Ly/N) / (N*N);
            }
        }

        double err = 0.0;
        for (int jx = 0; jx < N; jx++) {
            for (int jy = 0; jy < N; jy++) {
                err = std::max(err, std::abs(u[jx][jy] - (f4ex(jx*Lx/N, jy*Ly/N) - moy)));
            }
        }
        fichier4 << N << " " << err << "\n";
    }

    // Fonction 5
    Lx = 2*PI;
    Ly = PI;
    std::ofstream fichier5("dat/Erreur5.dat");
    for (int N = 4; N <= 40; N++) {
        std::vector<std::vector<double>> u = dim2(f5, N, N, Lx, Ly);

        double moy = 0.0;
        for (int jx = 0; jx < N; jx++) {
            for (int jy = 0; jy < N; jy++) {
                moy += f5ex(jx*Lx/N, jy*Ly/N) / (N*N);
            }
        }

        double err = 0.0;
        for (int jx = 0; jx < N; jx++) {
            for (int jy = 0; jy < N; jy++) {
                err = std::max(err, std::abs(u[jx][jy] - (f5ex(jx*Lx/N, jy*Ly/N) - moy)));
            }
        }
        fichier5 << N << " " << err << "\n";
    }

    // Fonction 6, try catch car pour certains N petits la condition en k=0 n'est pas respectee
    Lx = 2*PI;
    Ly = 2*PI;
    std::ofstream fichier6("dat/Erreur6.dat");
    for (int N = 4; N <= 40; N++) {
        try {
            std::vector<std::vector<double>> u = dim2(f6, N, N, Lx, Ly);

            double moy = 0.0;
            for (int jx = 0; jx < N; jx++) {
                for (int jy = 0; jy < N; jy++) {
                    moy += f6ex(jx*Lx/N, jy*Ly/N) / (N*N);
                }
            }

            double err = 0.0;
            for (int jx = 0; jx < N; jx++) {
                for (int jy = 0; jy < N; jy++) {
                    err = std::max(err, std::abs(u[jx][jy] - (f6ex(jx*Lx/N, jy*Ly/N) - moy)));
                }
            }
            fichier6 << N << " " << err << "\n";
        }
        catch (const std::invalid_argument& e) {
            std::cout << "f6, N=" << N << " : " << e.what() << "\n";
        }
    }

    return 0;
}
