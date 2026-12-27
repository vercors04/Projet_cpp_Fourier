#ifndef POLYNOME_H
#define POLYNOME_H
#include "FTVector.h"

// Polynome, on stocke ses coeficients du degre 0 au plus grand
class Polynome : public FTVector{
    private:
        
    public:
        Polynome(int N=0);
        Polynome(const FTVector&);

        Polynome prodNaif(const Polynome&) const;    // produit classique
        Polynome operator*(const Polynome&) const;   // produit par FFT
        

};

// meme produit par FFT mais en fonction externe
Polynome prod2PolyFFT(const Polynome&, const Polynome&);

// compare les coefficients a eps pres
bool egal(const Polynome&, const Polynome&, double eps = 1e-10);

#endif 
