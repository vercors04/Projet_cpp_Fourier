// Compare les solutions calculees et exacte

#include "fonctions.h"
#include "spectral.h"
#include "../complexe.h"

#include <vector>
#include <cmath>
#include <fstream>
#include <stdexcept>
#include <iostream>

using std::vector;

const double PI = 4*std::atan(1);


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

    std::ofstream fichier1("dat/Fonction1.dat");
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

    std::ofstream fichier2("dat/Fonction2.dat");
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

    double moy3 = 0.0;
    for (size_t i = 0; i < N; i++) moy3 += uex3[i] / N;
    for (size_t i = 0; i < N; i++) uex3[i] -= moy3;
    
    try {
        u3 = dim1(f3,N,L);
    }
    catch (const std::invalid_argument& e) {
        std::cerr << "Erreur : " << e.what() << '\n';
    }
    
    std::ofstream fichier3("dat/Fonction3.dat");
    if (!fichier3) {
        throw std::runtime_error("Erreur ouverture fichier");
    }
    for (size_t i = 0; i < N; ++i) {
        double x=i*L/N;
        fichier3 << x << " " << u3[i] << " " << uex3[i] << "\n";
    }
    fichier3.close();

    // Test dimension 2 sur la fonction 4
    int Nx=32;
    int Ny=32;
    double Lx=1.0;
    double Ly=1.0;
    vector<vector<double>> u4(Nx,vector<double>(Ny)),uex4(Nx,vector<double>(Ny));
    
    for (size_t jx = 0; jx < Nx; jx++) {
        for (size_t jy = 0; jy < Ny; jy++) {
            uex4[jx][jy] = f4ex(jx*Lx/Nx,jy*Ly/Ny);
        }
    }


    try {
        u4 = dim2(f4,Nx,Ny,Lx,Ly);
    }
    catch (const std::invalid_argument& e) {
        std::cerr << "Erreur : " << e.what() << '\n';
    }

    std::ofstream fichier4("dat/Fonction4.dat");
    if (!fichier4) {
        throw std::runtime_error("Erreur ouverture fichier");
    }

    for (size_t jx = 0; jx < Nx; jx++) {
        for (size_t jy = 0; jy < Ny; jy++) {
            double x=jx*Lx/Nx, y=jy*Ly/Ny;
            fichier4 << x << " " << y << " "
                 << u4[jx][jy] << " "
                 << uex4[jx][jy] << "\n";
        }
    }
    fichier4.close();

    // Test dimension 2 sur la fonction 5
    Nx=32;
    Ny=32;
    Lx=2*PI;
    Ly=PI;
    vector<vector<double>> u5(Nx,vector<double>(Ny)),uex5(Nx,vector<double>(Ny));
    
    for (size_t jx = 0; jx < Nx; jx++) {
        for (size_t jy = 0; jy < Ny; jy++) {
            uex5[jx][jy] = f5ex(jx*Lx/Nx,jy*Ly/Ny);
        }
    }


    try {
        u5 = dim2(f5,Nx,Ny,Lx,Ly);
    }
    catch (const std::invalid_argument& e) {
        std::cerr << "Erreur : " << e.what() << '\n';
    }

    std::ofstream fichier5("dat/Fonction5.dat");
    if (!fichier5) {
        throw std::runtime_error("Erreur ouverture fichier");
    }

    for (size_t jx = 0; jx < Nx; jx++) {
        for (size_t jy = 0; jy < Ny; jy++) {
            double x=jx*Lx/Nx, y=jy*Ly/Ny;
            fichier5 << x << " " << y << " "
                 << u5[jx][jy] << " "
                 << uex5[jx][jy] << "\n";
        }
    }
    fichier5.close();

    // Test dimension 2 sur la fonction 6
    Nx=32;
    Ny=32;
    Lx=2.0*PI;
    Ly=2.0*PI;
    vector<vector<double>> u6(Nx,vector<double>(Ny)),uex6(Nx,vector<double>(Ny));

    for (size_t jx = 0; jx < Nx; jx++) {
        for (size_t jy = 0; jy < Ny; jy++) {
            uex6[jx][jy] = f6ex(jx*Lx/Nx,jy*Ly/Ny);
        }
    }

    double moy6 = 0.0;
    for (size_t jx = 0; jx < Nx; jx++) {
        for (size_t jy = 0; jy < Ny; jy++) moy6 += uex6[jx][jy] / (Nx*Ny);
    }
    for (size_t jx = 0; jx < Nx; jx++) {
        for (size_t jy = 0; jy < Ny; jy++) uex6[jx][jy] -= moy6;
    }

    try {
        u6 = dim2(f6,Nx,Ny,Lx,Ly);
    }
    catch (const std::invalid_argument& e) {
        std::cerr << "Erreur : " << e.what() << '\n';
    }

    std::ofstream fichier6("dat/Fonction6.dat");
    if (!fichier6) {
        throw std::runtime_error("Erreur ouverture fichier");
    }

    for (size_t jx = 0; jx < Nx; jx++) {
        for (size_t jy = 0; jy < Ny; jy++) {
            double x=jx*Lx/Nx, y=jy*Ly/Ny;
            fichier6 << x << " " << y << " "
                 << u6[jx][jy] << " "
                 << uex6[jx][jy] << "\n";
        }
    }
    fichier6.close();

    return 0;
}

