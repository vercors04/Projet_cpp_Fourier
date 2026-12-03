#include "FTVector.h"
#include <iostream>
#include <cmath>

const double FTVector::PI = 4*atan(1);

FTVector::FTVector(int N):vector(N){}

FTVector FTVector::DFT()const{
    int N = size();
    FTVector U(N);
    double piN = PI/N;
    for (int k = 0; k<N ; k++) {
        for (int j = 0; j<N; j++){
            U[k]+=(*this)[j]*expIm(-2*k*j*piN);
        }
    }
    return U;
    
}