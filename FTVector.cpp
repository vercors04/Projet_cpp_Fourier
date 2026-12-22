#include "FTVector.h"
#include <cmath>
#include <iostream>
using namespace std;


// TODO : Penser à faire la documentation de toutes les fonctions 
// (Dans le .cpp ou le .h ?)

const double FTVector::PI = 4*atan(1);

int FTVector::check_size(int n){
    if (n < 0) {
            throw std::invalid_argument("Taille negative");
    }
    return n;
}

FTVector::FTVector(int N):vector<Complexe>(check_size(N)){}


// ---- DFT ----

FTVector FTVector::DFT()const{
    int N = size();
    FTVector U(N);
    double piN2 = 2 * PI/N;

    for (int k = 0; k<N ; k++) {
        for (int j = 0; j<N; j++){
            U[k] += (*this)[j]*expIm(-k*j*piN2);
        }
    }
    return U;
}

FTVector FTVector::DFTinv()const{
    int N = size();
    double Ninv = 1.0/N;
    FTVector u(N);
    double piN2 = 2 * PI * Ninv; // * Ninv au lieu de /N car une multiplication est moins lourde

    for (int j = 0; j<N ; j++) {
        for (int k = 0; k<N; k++){
            u[j] += (*this)[k]*expIm(j*k*piN2);
        }
        u[j] *= Complexe(Ninv);
    }
    return u;
}


// ---- FFT ----

FTVector FTVector::FFT()const{
    int N = size();

    if (N <= 1) {
        return *this;   // Pour que la recursion s'arrete
    }

    if (N & (N-1)) { // Si N n'est pas une puissance de 2
        // cerr<<"N doit etre une puissance de 2 pour la FFT, ici N = "<<N<<", on applique donc la DFT"<<endl; s'affiche en boucle a voir si on laisse
        // return DFT();

        int m=1;
        while(m<2*N-1){
            m*=2;
        }// plus petite puissance de 2 sup ou egale a 2N-1
 
        double piN = PI/N;
        FTVector b(N),b_star(N);
        for (int k = 0; k < N; k++) {
            b[k] = expIm(piN*k*k);
            b_star[k] = b[k].conjugate();
        }

        FTVector a_tilde(m), b_tilde(m);
        a_tilde[0] = (*this)[0]*b_star[0];
        b_tilde[0] = Complexe(1.0);
        for (int j = 1; j < N; j++) {
            a_tilde[j] = (*this)[j]*b_star[j];
            b_tilde[j] = b[j];
            b_tilde[m-j] = b[j]; // b_tilde = 0 pour b_tilde[N] jusqu'a b_tilde[N-m]
        }
        a_tilde = a_tilde.FFT();
        b_tilde = b_tilde.FFT();

        FTVector U(N);
        for (int j = 0; j < m; j++) {
            a_tilde[j] = a_tilde[j]*b_tilde[j]; // a_tilde est ecrase et devient y
        }
        a_tilde = a_tilde.FFTinv();
        for (int k = 0; k < N; k++) {
            U[k] = b_star[k]*a_tilde[k];
        }
        return U;

    }

    double piM = PI*2/N;
    FTVector v_pair(N/2);    // Vecteur intermediaire pour construire les composantes paires du vecteur U
    FTVector v_impair(N/2);  // Vecteur intermediaire pour construire les composantes impaires du vecteur U
    for (int j = 0; j<N/2 ; j++){
        v_pair[j] = (*this)[j] + (*this)[N/2 + j];
        v_impair[j] = expIm(-j*piM) * ((*this)[j]-(*this)[N/2 + j]);
    }

    v_pair=v_pair.FFT();
    v_impair=v_impair.FFT();

    FTVector U(N);           // Vecteur resultat
    for (int i = 0; i<N/2; i++){
        U[2*i] = v_pair[i];
        U[2*i + 1] = v_impair[i];
    }

    return U;
}


FTVector FTVector::FFTinv() const {
    //on utilise la formule FFTinv(U) = conj( FFT( conj(U) ) ) / N
    int N = size();
    FTVector u(N);
    for (int i = 0; i < N; i++)
        u[i] = (*this)[i].conjugate();

    u = u.FFT();

    for (int i = 0; i < N; i++)
        u[i] = u[i].conjugate() / Complexe(N);
    return u;
}

Complexe FTVector::expIm(double im) const{
    return Complexe(cos(im), sin(im));
}

// ----fct utiles----

void FTVector::affiche()const{
    for (size_t i=0; i<size(); i++){
        (*this)[i].affiche();
    }
    cout<<endl;
}

