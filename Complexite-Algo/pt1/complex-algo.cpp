// Compare la DFT et la FFT en fonction de N

#include "../../FTVector.h"

#include <iostream>
#include <chrono>
#include <fstream>



int main () {

    // Pour n puissance de 2
    std::ofstream fichier1("dat/time-DFT.dat");
    if (!fichier1) {
        std::cerr << "Erreur lors de l'ouverture du fichier." << std::endl;
        return 1;
    }

    std::cout << "N puissance de 2 :\n";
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

    std::ofstream fichier2("dat/time-FFT.dat");
    if (!fichier2) {
        std::cerr << "Erreur lors de l'ouverture du fichier." << std::endl;
        return 1;
    }

    std::cout << "FFT : Execution en cours ...\n";
    for (int N=2; N<=32768; N*=2){
        FTVector v(N);
        const auto start_FFT = std::chrono::high_resolution_clock::now();
        v.FFT();
        const auto end_FFT = std::chrono::high_resolution_clock::now();
        const double diff_FFT = std::chrono::duration<double>(end_FFT - start_FFT).count();
        fichier2 << N << " " << diff_FFT << "\n";
    }
    fichier2.close();


    // Pour n pas puissance de 2 (Pire cas pour Bluestein)
    std::ofstream fichier3("dat/time-DFT-QCQ1.dat");
    if (!fichier3) {
        std::cerr << "Erreur lors de l'ouverture du fichier." << std::endl;
        return 1;
    }

    std::cout << "N non puissance de 2, pire cas pour Bluestein :\n";
    std::cout << "DFT : Execution en cours ...\n";

    for (int N=2; N<=32768; N=2*N-1){
        FTVector v(N);
        const auto start_DFT = std::chrono::high_resolution_clock::now();
        v.DFT();
        const auto end_DFT = std::chrono::high_resolution_clock::now();
        const double diff_DFT = std::chrono::duration<double>(end_DFT - start_DFT).count();
        fichier3 << N << " " << diff_DFT << "\n";
    }
    fichier3.close();

    std::ofstream fichier4("dat/time-FFT-QCQ1.dat");
    if (!fichier4) {
        std::cerr << "Erreur lors de l'ouverture du fichier." << std::endl;
        return 1;
    }

    std::cout << "FFT : Execution en cours ...\n";
    for (int N=3; N<=32768; N=2*N-1){
        FTVector v(N);
        const auto start_FFT = std::chrono::high_resolution_clock::now();
        v.FFT();
        const auto end_FFT = std::chrono::high_resolution_clock::now();
        const double diff_FFT = std::chrono::duration<double>(end_FFT - start_FFT).count();
        fichier4 << N << " " << diff_FFT << "\n";
    }
    fichier4.close();

    // Pour n pas puissance de 2 (Meilleur cas pour Bluestein)
    std::ofstream fichier5("dat/time-DFT-QCQ2.dat");
    if (!fichier5) {
        std::cerr << "Erreur lors de l'ouverture du fichier." << std::endl;
        return 1;
    }

    std::cout << "N non puissance de 2, meilleur cas pour Bluestein :\n";
    std::cout << "DFT : Execution en cours ...\n";

    for (int N=3; N<=32768; N=2*N+1){
        FTVector v(N);
        const auto start_DFT = std::chrono::high_resolution_clock::now();
        v.DFT();
        const auto end_DFT = std::chrono::high_resolution_clock::now();
        const double diff_DFT = std::chrono::duration<double>(end_DFT - start_DFT).count();
        fichier5 << N << " " << diff_DFT << "\n";
    }
    fichier5.close();

    std::ofstream fichier6("dat/time-FFT-QCQ2.dat");
    if (!fichier6) {
        std::cerr << "Erreur lors de l'ouverture du fichier." << std::endl;
        return 1;
    }

    std::cout << "FFT : Execution en cours ...\n";
    for (int N=3; N<=32768; N=2*N+1){
        FTVector v(N);
        const auto start_FFT = std::chrono::high_resolution_clock::now();
        v.FFT();
        const auto end_FFT = std::chrono::high_resolution_clock::now();
        const double diff_FFT = std::chrono::duration<double>(end_FFT - start_FFT).count();
        fichier6 << N << " " << diff_FFT << "\n";
    }
    fichier6.close();

    return 0;
}
