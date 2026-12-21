#include "../../FTVector.h"

#include <iostream>
#include <chrono>
#include <fstream>



int main () {
    
    std::ofstream fichier1("time-DFT.dat");
    if (!fichier1) {
        std::cerr << "Erreur lors de l'ouverture du fichier." << std::endl;
        return 1;
    }

    std::cout << "DFT : Execution en cours ...\n";

    for (int N=2; N<=32768; N*=2){
        FTVector v(N);
        const auto start_DFT = std::chrono::high_resolution_clock::now();
        v.DFT();
        const auto end_DFT = std::chrono::high_resolution_clock::now();
        const double diff_DFT = std::chrono::duration<double>(end_DFT - start_DFT).count();
        fichier1 << N << " " << diff_DFT << "\n";
    }
    fichier1.close();

    std::ofstream fichier2("time-FFT.dat");
    if (!fichier2) {
        std::cerr << "Erreur lors de l'ouverture du fichier." << std::endl;
        return 1;
    }

    std::cout << "FFT : Execution en cours ...\n";
    for (int N=2; N<=1e5; N*=2){
        FTVector v(N);
        const auto start_FFT = std::chrono::high_resolution_clock::now();
        v.FFT();
        const auto end_FFT = std::chrono::high_resolution_clock::now();
        const double diff_FFT = std::chrono::duration<double>(end_FFT - start_FFT).count();
        fichier2 << N << " " << diff_FFT << "\n";
    }
    fichier2.close();

    return 0;
}
