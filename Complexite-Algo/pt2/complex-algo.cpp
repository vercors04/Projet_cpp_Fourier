// Compare le produit naif et le produit par FFT en fonction de N

#include "../../FTVector.h"
#include "../../polynome.h"

#include <iostream>
#include <chrono>
#include <fstream>



int main () {
    
    std::ofstream fichier1("dat/time-prodNaif.dat");
    if (!fichier1) {
        std::cerr << "Erreur lors de l'ouverture du fichier." << std::endl;
        return 1;
    }

    std::cout << "prodNaif : Execution en cours ...\n";

    for (int N=2; N<=32768; N*=2){
        Polynome P(N);
        Polynome Q(N);
        const auto start_prodNaif = std::chrono::high_resolution_clock::now();
        P.prodNaif(Q);
        const auto end_prodNaif = std::chrono::high_resolution_clock::now();
        const double diff_prodNaif = std::chrono::duration<double>(end_prodNaif - start_prodNaif).count();
        fichier1 << N << " " << diff_prodNaif << "\n";
    }
    fichier1.close();

    std::ofstream fichier2("dat/time-prodFFT.dat");
    if (!fichier2) {
        std::cerr << "Erreur lors de l'ouverture du fichier." << std::endl;
        return 1;
    }

    std::cout << "prodFFT : Execution en cours ...\n";
    for (int N=2; N<=1e5; N*=2){
        Polynome P(N);
        Polynome Q(N);
        const auto start_prodFFT = std::chrono::high_resolution_clock::now();
        P*Q;
        const auto end_prodFFT = std::chrono::high_resolution_clock::now();
        const double diff_prodFFT = std::chrono::duration<double>(end_prodFFT - start_prodFFT).count();
        fichier2 << N << " " << diff_prodFFT << "\n";
    }
    fichier2.close();

    return 0;
}
