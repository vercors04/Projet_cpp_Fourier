#include <iostream>
#include "complexe.h"
#include "polynome.h"
#include "FTVector.h"
using namespace std;

int main() {
    // ==== test polynomes ===
    Polynome P(4);
    Polynome Q(4);
    for (int i = 0; i < P.size(); i++) {
        P[i] = Complexe(i+1);
        Q[i] = Complexe(i+1);
    }
    Polynome R = P.prodNaif(Q);
    R.affiche();




    return 0;
}

