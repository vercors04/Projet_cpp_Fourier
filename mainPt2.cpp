#include <iostream>
#include "complexe.h"
#include "polynome.h"
#include "FTVector.h"
using namespace std;

int main() {
    // ==== test polynomes ===

    cout<<"(1 + 2x)(3 + x) = 3 + 7x + 2x^2"<<endl;
    Polynome P(2), Q(2);
    P[0] = Complexe(1); P[1] = Complexe(2);
    Q[0] = Complexe(3); Q[1] = Complexe(1);

    cout << "Produit naif :" << endl;
    P.prodNaif(Q).affiche();
    cout << "Produit FFT :" << endl;
    (P*Q).affiche();




    return 0;
}

