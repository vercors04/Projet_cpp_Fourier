#ifndef FTVECTOR_H
#define FTVECTOR_H
#include <vector> 
#include "complexe.h"

class FTVector : public std::vector<Complexe> {
    private :
        static const double PI;
        static int check_size(int);
        Complexe expIm(double) const;

    public :
        FTVector(int N=0);

        FTVector DFT() const;
        FTVector DFTinv() const;

        FTVector FFT() const;
        FTVector FFTinv() const;

        void affiche() const;
};


#endif
