#include "polynome.h"
#include "FTVector.h"

// TODO : Penser à faire la documentation de toutes les fonctions 
// (Dans le .cpp ou le .h ?)

Polynome::Polynome(int N):FTVector(N){}

Polynome Polynome::prodNaif(const Polynome& Q) const{
    int Rsize = (*this).size()+Q.size()+1;
    Polynome R(Rsize);

    for (int k = 0; k < Rsize; k++) {
        R[k] = 0;
        for (int n = 0; n < k+1; n++) {
            R[k] += (*this)[n] * Q[k-n];
        }
    }

    return R;
}

Polynome Polynome::operator*(const Polynome& Q) const{
    int Rsize = (*this).size()+Q.size()+1;

    // TODO : Utiliser la méthode donnée dans l'article sur moodle.
    // Je pense qu'on a besoin d'un constructeur par copie pour créer des 
    // polynomes P2 et Q2 qui sont les versions de P et Q avec les 0 en plus 
    // à la fin.

    Polynome R(Rsize);

    return R;
}

Polynome prod2PolyFFT(const Polynome& P, const Polynome& Q){
    int Rsize = P.size()+Q.size()+1;
    
    // TODO : Réutiliser la même méthode que operator*

    Polynome R(Rsize);

    return R;
}
