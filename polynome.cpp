#include "polynome.h"
#include "FTVector.h"


// TODO : Penser à faire la documentation de toutes les fonctions 
// (Dans le .cpp ou le .h ?)

Polynome::Polynome(int N):FTVector(N){}

Polynome::Polynome(const FTVector& P):Polynome(P.size()){
    for (std::size_t i = 0; i<size(); i++){ // size() renvoie un size_t donc il faut que i le soit
        (*this)[i]=P[i];                    // aussi pour eviter un warning
    }
}

Polynome Polynome::prodNaif(const Polynome& Q) const{
    int Psize=size(), Qsize=Q.size();
    if (Psize==0 || Qsize==0) {
        return Polynome(0);
    }
    int Rsize = Psize + Qsize - 1;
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

    if (size()==0 || Q.size()==0) {
        return Polynome(0);
    }

    int Rsize = size()+Q.size()-1; //nombre de coeficients du produit

    int n = 1;
    while (n<Rsize){
        n*=2;
    }//plus petite puissance de 2 superieure ou égale a Rsize pour pouvoir appliquer la FFT

    Polynome P2(*this);
    Polynome Q2(Q);
    P2.resize(n,Complexe(0));
    Q2.resize(n,Complexe(0));
    Polynome P3 = P2.FFT();
    Polynome Q3 = Q2.FFT();

    Polynome R(n);      
    for (int i =0;i<n;i++){
        R[i]=P3[i]*Q3[i];
    }

    R = R.FFTinv();
    R.resize(Rsize);
    return R;
}

Polynome prod2PolyFFT(const Polynome& P, const Polynome& Q){
    return P*Q;
}


bool egal(const Polynome& P, const Polynome& Q, double eps){
    if (P.size() != Q.size()) return false;
    for (std::size_t i = 0; i < P.size(); i++)
        if ((P[i] - Q[i]).norm() >= eps) return false;
    return true;
}
