// Calcule les erreurs en fonction de N en dimension 1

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

    // Fonction 1
    double L = 2*PI;
    std::ofstream fichier1("dat/Erreur1.dat");
    for (int N = 4; N <= 40; N++) {
        std::vector<double> u = dim1(f1, N, L);

        double moy = 0.0;
        for (int j = 0; j < N; j++) moy += f1ex(j*L/N) / N;

        double err = 0.0;
        for (int j = 0; j < N; j++) {
            err = std::max(err, std::abs(u[j] - (f1ex(j*L/N) - moy)));
        }
        fichier1 << N << " " << err << "\n";
    }

    // Fonction 2
    L = 2.0;
    std::ofstream fichier2("dat/Erreur2.dat");
    for (int N = 4; N <= 40; N++) {
        std::vector<double> u = dim1(f2, N, L);

        double moy = 0.0;
        for (int j = 0; j < N; j++) moy += f2ex(j*L/N) / N;

        double err = 0.0;
        for (int j = 0; j < N; j++) {
            err = std::max(err, std::abs(u[j] - (f2ex(j*L/N) - moy)));
        }
        fichier2 << N << " " << err << "\n";
    }

    // Fonction 3, try/catch car pour certains N petits la condition en k=0 n'est pas respectee
    L = 2*PI;
    std::ofstream fichier3("dat/Erreur3.dat");
    for (int N = 4; N <= 40; N++) {
        try {
            std::vector<double> u = dim1(f3, N, L);

            double moy = 0.0;
            for (int j = 0; j < N; j++) moy += f3ex(j*L/N) / N;

            double err = 0.0;
            for (int j = 0; j < N; j++) {
                err = std::max(err, std::abs(u[j] - (f3ex(j*L/N) - moy)));
            }
            fichier3 << N << " " << err << "\n";
        }
        catch (const std::invalid_argument& e) {
            std::cout << "f3, N=" << N << " : " << e.what() << "\n";
        }
    }

    return 0;
}
