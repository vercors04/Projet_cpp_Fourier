#include "fonctions.h"
#include "../complexe.h"

#include <vector>
#include <cmath>
#include <fstream>
#include <stdexcept>
#include <iostream>

using std::vector;

const double PI = 4*std::atan(1);

std::vector<double> dim1(Complexe (*f)(double), int, double);

int main () {
    
    // Test dimension 1 sur la fonction 1
    int N=32;
    double L=2*PI;
    vector<double> u1(N),uex1(N);
    for (size_t i = 0; i < N; i++) {
        uex1[i] = f1ex(i*L/N);
    }
    
    try {
        u1 = dim1(f1,N,L);
    }
    catch (const std::invalid_argument& e) {
        std::cerr << "Erreur : " << e.what() << '\n';
    }
    
    std::ofstream fichier1("Fonction1.dat");
    if (!fichier1) {
        throw std::runtime_error("Erreur ouverture fichier");
    }
    for (size_t i = 0; i < N; ++i) {
        double x=i*L/N;
        fichier1 << x << " " << u1[i] << " " << uex1[i] << "\n";
    }
    fichier1.close();

    // Test dimension 1 sur la fonction 2
    N=32;
    L=2.0;
    vector<double> u2(N),uex2(N);
    for (size_t i = 0; i < N; i++) {
        uex2[i] = f2ex(i*L/N);
    }
    
    try {
        u2 = dim1(f2,N,L);
    }
    catch (const std::invalid_argument& e) {
        std::cerr << "Erreur : " << e.what() << '\n';
    }
    
    std::ofstream fichier2("Fonction2.dat");
    if (!fichier2) {
        throw std::runtime_error("Erreur ouverture fichier");
    }
    for (size_t i = 0; i < N; ++i) {
        double x=i*L/N;
        fichier2 << x << " " << u2[i] << " " << uex2[i] << "\n";
    }
    fichier2.close();
    
    // Test dimension 1 sur la fonction 3
    N=512;
    L=2*PI;
    vector<double> u3(N),uex3(N);
    for (size_t i = 0; i < N; i++) {
        uex3[i] = f3ex(i*L/N);
    }
    
    try {
        u3 = dim1(f3,N,L);
    }
    catch (const std::invalid_argument& e) {
        std::cerr << "Erreur : " << e.what() << '\n';
    }
    
    std::ofstream fichier3("Fonction3.dat");
    if (!fichier3) {
        throw std::runtime_error("Erreur ouverture fichier");
    }
    for (size_t i = 0; i < N; ++i) {
        double x=i*L/N;
        fichier3 << x << " " << u3[i] << " " << uex3[i] << "\n";
    }
    fichier3.close();

    return 0;
}

