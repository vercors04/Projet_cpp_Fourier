#include "FTVector.h"
#include <cmath>

const double FTVector::PI = 4*atan(1);

FTVector::FTVector(int N):vector(N){}

FTVector FTVector::DFT()const{
    int N = size();
    FTVector U(N);
    double piN2 = 2 * PI/N;
    for (int k = 0; k<N ; k++) {
        for (int j = 0; j<N; j++){
            U[k]+=(*this)[j]*expIm(-k*j*piN2);
        }
    }
    return U;
}

FTVector FTVector::DFTinv()const{
    int N = size();
    double Ninv = 1/N;
    FTVector u(N);
    double piN2 = 2 * PI * Ninv; // * Ninv au lieu de /N car une multiplication est moins lourde
    for (int j = 0; j<N ; j++) {
        for (int k = 0; k<N; k++){
            u[j]+= (*this)[k]*expIm(j*k*piN2);
        }
        u[j]*=Ninv;
    }
    return u;
}

FTVector FTVector::FFT()const{
    int N = size();
    double piM = PI*2/N;
    FTVector v_pair(N/2);    //vecteur intermediaire pour construire les composantes paires du vecteur U
    FTVector v_impair(N/2);  //vecteur intermediaire pour construire les composantes impaires du vecteur U
    for (int j = 0; j<N/2 ; j++){
        v_pair[j]=(*this)[j]+(*this)[N/2 + j];
        v_impair[j]=expIm(-j*piM)*((*this)[j]-(*this)[N/2 + j]);
    }

    v_pair=v_pair.DFT();
    v_impair=v_impair.DFT();

    FTVector U(N);           //vecteur resultat
    for (int i = 0; i<N/2; i++){
        U[2*i]=v_pair[i];
        U[2*i + 1]=v_impair[i];
    }

    return U;
}