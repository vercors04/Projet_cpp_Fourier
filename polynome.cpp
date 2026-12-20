#include "polynome.h"
#include "FTVector.h"


// TODO : Penser à faire la documentation de toutes les fonctions 
// (Dans le .cpp ou le .h ?)

Polynome::Polynome(int N):FTVector(N){}

Polynome::Polynome(const Polynome& P):Polynome(P.size()){
    for (int i = 0; i<size(); i++){
        (*this)[i]=P[i];
    }
}

Polynome::Polynome(const FTVector& P):Polynome(P.size()){
    for (int i = 0; i<size(); i++){
        (*this)[i]=P[i];
    }
}

Polynome Polynome::prodNaif(const Polynome& Q) const{
    int Psize=size(), Qsize=Q.size();
    if (Psize==0 || Qsize==0) {
        return Polynome(0);
    }
    int Rsize = Psize + Qsize + 1;
    Polynome R(Rsize);
    Polynome P2(*this);
    Polynome Q2(Q);
    P2.resize(Rsize,Complexe(0));
    Q2.resize(Rsize,Complexe(0));

    for (int k = 0; k < Rsize; k++) {
        R[k] = Complexe(0);
        for (int n = 0; n < k+1; n++) {
            R[k] += P2[n] * Q2[k-n];
        }
    }

    return R;
}

Polynome Polynome::operator*(const Polynome& Q) const{

    // TODO : reformuler de maniere a obtenir Rsize puissance de 2 le plus petit
    // possible et plus grand que p+q+1
    
    int Rsize = size()+Q.size()+1;
    Polynome P2(*this);
    Polynome Q2(Q);
    P2.resize(Rsize,Complexe(0));
    Q2.resize(Rsize,Complexe(0));
    Polynome P3 = P2.FFT();
    Polynome Q3 = Q2.FFT();

    Polynome R(Rsize);
    for (int i =0;i<Rsize;i++){
        R[i]=P3[i]*Q3[i];
    }

    R = R.FFTinv();

    return R;
}

Polynome prod2PolyFFT(const Polynome& P, const Polynome& Q){
    return P*Q;
}
