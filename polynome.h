#ifndef POLYNOME_H
#define POLYNOME_H
#include "FTVector.h"

class Polynome : public FTVector{
    private:
        
    public:
        Polynome(int N=0);
        Polynome(const FTVector&);

        Polynome prodNaif(const Polynome&) const;
        Polynome operator*(const Polynome&) const;
        

};

Polynome prod2PolyFFT(const Polynome&, const Polynome&);
bool egal(const Polynome&, const Polynome&, double eps = 1e-10);

#endif // !POLYNOME_H
