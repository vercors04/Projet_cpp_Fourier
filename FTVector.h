#ifndef FTVECTOR_H
#define FTVECTOR_H
#include <vector> 
#include "complexe.h"

// Vecteur de complexes sur lequel on applique les transformees de Fourier
class FTVector : public std::vector<Complexe> {
    private :
        static const double PI;
        static int check_size(int);     
        Complexe expIm(double) const;   

    public :
        FTVector(int N=0);

        // DFT et son inverse, en O(N^2)
        FTVector DFT() const;
        FTVector DFTinv() const;

        // FFT et son inverse, en O(N log N)
        // si N n'est pas une puissance de 2 on utilise Bluestein
        FTVector FFT() const;
        FTVector FFTinv() const;

        void affiche() const;
};


#endif
