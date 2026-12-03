#include "FTVector.h"
#include <iostream>
#include <cmath>

const double STVector::PI = 4*arctan(1);

FTVector::FTVector(int N):vector(N);

FTVector FTVector::DFT()const{
    FTVector U(N);
    double piN = PI/N;
    for (int k = 0; k<N ; k++) {
        for (int j = 0; j<N; j++){
            U[k]+=(*this)[j]*expIm(-2*k*j*piN)
        }
    }
    return U;
    
}