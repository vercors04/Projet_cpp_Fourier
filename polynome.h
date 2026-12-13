#ifndef POLYNOME_H
#define POLYNOME_H
#include "FTVector.h"

class Polynome : public FTVector{
    private:
        
    public:
        Polynome(int N=0);

        Polynome prodNaif(const Polynome&) const;
        Polynome operator*(const Polynome&) const;

};

Polynome prod2PolyFFT(const Polynome&, const Polynome&);

#endif // !POLYNOME_H
